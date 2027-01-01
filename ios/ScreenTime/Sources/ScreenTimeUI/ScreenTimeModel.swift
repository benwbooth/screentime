import AcornKit
import ScreenTimeClient
import Foundation
import Observation

/// Screen Time's state: the server, the session and today's overview, all
/// through screentime-parent (Rust), which signs in again by itself when
/// the server's short session idles out. The admin password is saved
/// behind Face ID (SavedLogin): signing out keeps it, and after signing out
/// or a restart of the app, Face ID signs back in.
@MainActor
@Observable
public final class ScreenTimeModel {
    public static let serverKey = "screentime.server"
    public static func resolvedServer() -> String {
        let s = UserDefaults.standard.string(forKey: serverKey)?.trimmingCharacters(in: .whitespacesAndNewlines) ?? ""
        return screentimeServer(server: s)
    }
    /// Where the first version kept the password (no Face ID); moved on launch.
    private static let oldPasswordKey = "screentime.password"

    /// The signed-in model, for background refreshes (nil when signed out
    /// or the app was restarted: the password needs Face ID then).
    static weak var live: ScreenTimeModel?

    private(set) var client: ScreentimeClient
    private(set) var signedIn: Bool
    /// A password is saved behind Face ID.
    private(set) var savedLogin: Bool
    /// The sign-in screen asks for Face ID by itself (not right after Sign Out).
    var autoUnlock = true
    private(set) var overview: ScreentimeOverview?
    private var refreshID = 0
    /// Loaded at least once (or failed): the first spinner goes.
    private(set) var loaded = false
    var busy = false
    /// A short note at the bottom of the screen: what was done, or what went wrong.
    var message: String?
    var messageIsError = false

    init() {
        #if DEBUG
        // Simulator tests (scripts/sim): `-screentimeTestServer URL -screentimeTestPassword P`
        // point at a scratch server without signing in. Debug builds only.
        if let s = UserDefaults.standard.string(forKey: "screentimeTestServer"),
           let p = UserDefaults.standard.string(forKey: "screentimeTestPassword") {
            client = ScreentimeClient(server: s, password: p)
            signedIn = true
            savedLogin = false
            Self.live = self
            return
        }
        #endif
        let server = UserDefaults.standard.string(forKey: Self.serverKey) ?? ""
        let old = Keychain.get(Self.oldPasswordKey) ?? ""
        client = ScreentimeClient(server: server, password: old)
        signedIn = !old.isEmpty
        savedLogin = SavedLogin.isSaved(.screentime) || !old.isEmpty
        if !old.isEmpty {
            Keychain.set(Self.oldPasswordKey, nil)
            Task { await SavedLogin.save(.screentime, username: "admin", password: old) }
            Self.live = self
        }
    }

    var serverURL: String { client.server() }

    // MARK: session

    func signIn(password: String, server: String) async -> String? {
        busy = true
        defer { busy = false }
        let server = screentimeServer(server: server)
        if server != client.server() {
            UserDefaults.standard.set(server, forKey: Self.serverKey)
            client = ScreentimeClient(server: server, password: "")
        }
        do {
            try await client.login(password: password)
            signedIn = true
            Self.live = self
            savedLogin = await SavedLogin.save(.screentime, username: "admin", password: password)
            await refresh()
            return nil
        } catch {
            return Self.text(error)
        }
    }

    /// Signs in with the password saved behind Face ID.
    func unlock() async -> String? {
        guard let login = await SavedLogin.load(.screentime, reason: "Sign in to Screen Time") else {
            savedLogin = SavedLogin.isSaved(.screentime)
            return nil
        }
        return await signIn(password: login.password, server: client.server())
    }

    /// Ends the session; `forget` also deletes the saved password.
    func signOut(forget: Bool = false) async {
        await client.signOut()
        if forget {
            SavedLogin.forget(.screentime)
            savedLogin = false
        }
        autoUnlock = false
        signedIn = false
        Self.live = nil
        overview = nil
        loaded = false
        ScreenTimeAlerts.update(requests: [])
    }

    /// Leaving Screen Time (another section, or the app goes to the
    /// background) ends the session, so nobody else picks up the phone into
    /// the parent's controls. Unlike Sign Out, coming back asks for Face ID
    /// by itself, and the badge stays as it was.
    func lock() async {
        guard signedIn else { return }
        signedIn = false
        Self.live = nil
        overview = nil
        loaded = false
        message = nil
        autoUnlock = true
        await client.signOut()
    }

    // MARK: today

    func refresh() async {
        guard signedIn else { return }
        refreshID += 1
        let id = refreshID
        do {
            let o = try await client.overview()
            guard signedIn, id == refreshID else { return }
            overview = o
            ScreenTimeAlerts.update(requests: o.requests)
        } catch {
            guard signedIn, id == refreshID else { return }
            handle(error)
        }
        loaded = true
    }

    /// Runs a change, shows what it did, then reloads today.
    func act(_ change: @escaping (ScreentimeClient) async throws -> String) {
        let client = self.client
        Task {
            busy = true
            defer { busy = false }
            do {
                say(try await change(client), error: false)
                await refresh()
            } catch {
                handle(error)
            }
        }
    }

    /// Keep the editor open with its draft when the write fails.
    func saveDowntime(username: String, windows: [ScreentimeDowntime]) async -> String? {
        busy = true
        defer { busy = false }
        do {
            let result = try await client.setDowntime(username: username, windows: windows)
            guard signedIn else { return nil }
            // Keep the accepted schedule even if the follow-up read fails.
            if let index = overview?.kids.firstIndex(where: { $0.username == username }) {
                overview?.kids[index].downtime = windows
            } else if overview?.wifi?.username == username {
                overview?.wifi?.downtime = windows
            }
            say(result, error: false)
            await refresh()
            return nil
        } catch {
            if case ScreentimeError.SignIn = error { handle(error) }
            return Self.text(error)
        }
    }

    private func handle(_ error: Error) {
        if case ScreentimeError.SignIn = error {
            // The password stopped working (changed elsewhere): ask again.
            SavedLogin.forget(.screentime)
            savedLogin = false
            signedIn = false
            Self.live = nil
            overview = nil
            loaded = false
        }
        say(Self.text(error), error: true)
    }

    func say(_ text: String, error: Bool) {
        message = text
        messageIsError = error
    }

    /// The error's own words (screentime-parent's errors carry them).
    static func text(_ error: Error) -> String {
        guard let e = error as? ScreentimeError else { return error.localizedDescription }
        switch e {
        case .SignIn(let m), .WrongPassword(let m), .TooManyTries(let m), .Offline(let m), .Failed(let m): return m
        }
    }
}

/// Time requests as notifications and Screen Time's badge, whether found
/// while the app is open or by Acorn's background refresh. A request is
/// announced once; the badge counts the ones still waiting.
@MainActor
public enum ScreenTimeAlerts {
    private static let seenKey = "screentime.notifiedRequests"

    /// At launch: check for requests in background refreshes.
    public static func install() {
        AppHost.registerBackgroundJob(.screentime) {
            await ScreenTimeAlerts.check()
        }
    }

    /// One look at the server while signed in (the saved password needs
    /// Face ID, so nothing after signing out or a restart of the app).
    public static func check() async {
        guard let model = ScreenTimeModel.live, model.signedIn else { return }
        await model.refresh()
    }

    public static func update(requests: [ScreentimeRequest]) {
        AppHost.setBadge(.screentime, requests.count)
        let seen = Set((UserDefaults.standard.array(forKey: seenKey) as? [Int64]) ?? [])
        for r in requests where !seen.contains(r.id) {
            AppHost.notify(.screentime, r.title, r.body, "requests", "requests")
        }
        // Only the ones still waiting are remembered (ids never come back).
        UserDefaults.standard.set(requests.map(\.id), forKey: seenKey)
    }
}
