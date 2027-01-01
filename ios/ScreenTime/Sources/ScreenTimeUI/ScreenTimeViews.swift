import AcornKit
import ScreenTimeClient
import SwiftUI

/// The Screen Time section: the parent's side of the family's screen-time
/// limits (the web UI's Today tab): requests, each kid, the Wi-Fi.
public struct ScreenTimeView: View {
    @State private var model = ScreenTimeModel()
    @State private var path: [String] = []
    @Environment(\.subApp) private var subApp
    @Environment(\.scenePhase) private var phase

    /// Screen Time is in front and the app isn't in the background. (Not
    /// subApp.isActive: Face ID's own prompt and Control Center make the
    /// scene inactive, and those mustn't sign out.)
    private var onScreen: Bool {
        (subApp?.isFront ?? true) && phase != .background
    }

    public init() {}

    public var body: some View {
        Group {
            if model.signedIn {
                NavigationStack(path: $path) {
                    ScreenTimeToday()
                        .navigationDestination(for: String.self) { username in
                            ScreenTimeKidPage(username: username)
                        }
                }
            } else {
                NavigationStack { ScreenTimeSignIn() }
            }
        }
        .environment(model)
        .tint(SubAppID.screentime.tint)
        .overlay(alignment: .bottom) {
            if let m = model.message {
                Label(m, systemImage: model.messageIsError ? "exclamationmark.triangle.fill" : "checkmark.circle.fill")
                    .font(.subheadline).padding(.horizontal, 14).padding(.vertical, 10)
                    .background(.thickMaterial, in: .capsule).padding(.horizontal).padding(.bottom, 24)
                    .onTapGesture { model.message = nil }
                    .task(id: m) { try? await Task.sleep(for: .seconds(4)); if model.message == m { model.message = nil } }
            }
        }
        // While on screen, keep today fresh (requests arrive, time runs down).
        .task(id: (subApp?.isActive ?? true) && model.signedIn) {
            guard (subApp?.isActive ?? true) && model.signedIn else { return }
            while !Task.isCancelled {
                await model.refresh()
                try? await Task.sleep(for: .seconds(15))
            }
        }
        // Leaving Screen Time signs out; Face ID signs back in on return.
        .onChange(of: onScreen) { _, now in
            guard !now else { return }
            path = []
            Task { await model.lock() }
        }
        .onAcornRoute { r in
            // acorn://screentime/requests (a request's notification), kid/<username>
            let parts = r.split(separator: "/").map(String.init)
            if parts.first == "kid", parts.count > 1 { path = [parts[1]] } else { path = [] }
            Task { await model.refresh() }
        }
    }
}

// MARK: today

struct ScreenTimeToday: View {
    @Environment(ScreenTimeModel.self) private var model

    var body: some View {
        List {
            if let o = model.overview {
                if !o.requests.isEmpty {
                    Section("Asking for more time") {
                        ForEach(o.requests, id: \.id) { r in ScreenTimeRequestRow(request: r) }
                    }
                }
                Section {
                    ForEach(o.kids, id: \.username) { k in
                        NavigationLink(value: k.username) { ScreenTimeKidRow(kid: k) }
                    }
                    if let w = o.wifi {
                        NavigationLink(value: w.username) { ScreenTimeKidRow(kid: w) }
                    }
                } header: {
                    Text("Kids and Wi-Fi")
                } footer: {
                    if o.kids.isEmpty {
                        Text("No kids yet. Kids appear here once a computer checks in for them, or add one in the web UI's Schedules.")
                    }
                }
            } else if model.loaded {
                ContentUnavailableView {
                    Label("Can't load today", systemImage: "wifi.exclamationmark")
                } description: {
                    Text("Away from home, connect the VPN first.")
                } actions: {
                    Button("Try Again") { Task { await model.refresh() } }
                }
            } else {
                ProgressView().frame(maxWidth: .infinity).listRowBackground(Color.clear)
            }
        }
        .navigationTitle("Today")
        .refreshable { await model.refresh() }
        .toolbar {
            ToolbarItem(placement: .topBarTrailing) {
                Menu {
                    Text(model.serverURL)
                    if let url = URL(string: model.serverURL) {
                        Link(destination: url) { Label("Open the Web UI", systemImage: "safari") }
                    }
                    Button { Task { await model.signOut() } } label: {
                        Label("Sign Out", systemImage: "rectangle.portrait.and.arrow.right")
                    }
                    Button(role: .destructive) { Task { await model.signOut(forget: true) } } label: {
                        Label("Sign Out and Forget Password", systemImage: "key.slash")
                    }
                } label: {
                    Image(systemName: "ellipsis.circle")
                }
                .accessibilityLabel("More")
            }
        }
    }
}

struct ScreenTimeAvatar: View {
    let kid: ScreentimeKid
    var size: CGFloat = 40

    var body: some View {
        ZStack {
            Circle().fill(SubAppID.screentime.tint.gradient)
            if kid.wifi != nil {
                Image(systemName: "wifi").font(.system(size: size * 0.42, weight: .semibold))
            } else {
                Text(kid.initial).font(.system(size: size * 0.45, weight: .semibold, design: .rounded))
            }
        }
        .foregroundStyle(.white)
        .frame(width: size, height: size)
        .accessibilityHidden(true)
    }
}

extension ScreentimeTone {
    var color: Color {
        switch self {
        case .ok: return .green
        case .warn: return .orange
        case .off: return .red
        }
    }
}

struct ScreenTimeKidRow: View {
    let kid: ScreentimeKid

    var body: some View {
        HStack(spacing: 12) {
            ScreenTimeAvatar(kid: kid)
            VStack(alignment: .leading, spacing: 2) {
                HStack(spacing: 6) {
                    Text(kid.name).font(.headline)
                    if kid.lockedAll || !kid.lockedOn.isEmpty {
                        Image(systemName: "lock.fill").font(.caption).foregroundStyle(.secondary)
                            .accessibilityLabel("Locked")
                    }
                }
                Text(kid.left).font(.subheadline.weight(.medium)).foregroundStyle(kid.tone.color)
                if let first = kid.details.first {
                    Text(first).font(.caption).foregroundStyle(.secondary).lineLimit(1)
                }
            }
        }
        .padding(.vertical, 2)
    }
}

/// A request with its answers: No, the quick amounts (the asked-for one
/// highlighted) and Custom.
struct ScreenTimeRequestRow: View {
    @Environment(ScreenTimeModel.self) private var model
    let request: ScreentimeRequest

    var body: some View {
        VStack(alignment: .leading, spacing: 8) {
            Text("\(Text(request.name).bold()) \(request.asked)")
            Text("on \(request.host) · \(ScreenTimeFormat.time(request.createdAt))")
                .font(.caption).foregroundStyle(.secondary)
            if let reason = request.reason {
                Text("“\(reason)”").font(.callout).italic()
                    .padding(8).frame(maxWidth: .infinity, alignment: .leading)
                    .background(.quaternary.opacity(0.5), in: .rect(cornerRadius: 8))
            }
            ScreenTimeMinutePicker(withNo: true, suggested: request.requestedMinutes, verb: "Give") { m in
                let (id, name) = (request.id, request.name)
                model.act { try await $0.answerRequest(id: id, name: name, minutes: m) }
            }
        }
        .padding(.vertical, 4)
    }
}

// MARK: a kid

struct ScreenTimeKidPage: View {
    @Environment(ScreenTimeModel.self) private var model
    let username: String
    @State private var confirmWifi = false
    @State private var editingDowntime = false

    private var kid: ScreentimeKid? {
        guard let o = model.overview else { return nil }
        return (o.kids + (o.wifi.map { [$0] } ?? [])).first { $0.username == username }
    }

    var body: some View {
        Group {
            if let kid { form(kid) } else { ProgressView() }
        }
        .navigationTitle(kid?.name ?? "")
        .sheet(isPresented: $editingDowntime) {
            if let kid { ScreenTimeDowntimeEditor(kid: kid) }
        }
        .navigationBarTitleDisplayMode(.inline)
        .refreshable { await model.refresh() }
    }

    @ViewBuilder
    private func form(_ kid: ScreentimeKid) -> some View {
        let isWifi = kid.wifi != nil
        let computers = model.overview?.computers ?? []
        Form {
            Section {
                HStack(spacing: 14) {
                    ScreenTimeAvatar(kid: kid, size: 56)
                    VStack(alignment: .leading, spacing: 2) {
                        Text(kid.name).font(.title3.bold())
                        Text(kid.left).font(.title2.weight(.semibold)).foregroundStyle(kid.tone.color)
                    }
                }
                ForEach(kid.details, id: \.self) { d in
                    Text(d).font(.subheadline).foregroundStyle(.secondary)
                }
                if let err = kid.wifi?.error {
                    Text(err + (kid.wifi?.errorAt.map { " (\(ScreenTimeFormat.time($0)))" } ?? ""))
                        .font(.footnote).foregroundStyle(.red)
                }
            }

            Section {
                Button {
                    editingDowntime = true
                } label: {
                    LabeledContent("Downtime", value: kid.downtime.isEmpty ? "None" : "\(kid.downtime.count) scheduled")
                }
            }

            Section("Add time") {
                ScreenTimeMinutePicker(verb: "Add") { m in
                    let (u, n) = (kid.username, kid.name)
                    model.act { try await $0.adjustTime(username: u, name: n, minutes: Int64(m)) }
                }
            }
            Section("Take time away") {
                ScreenTimeMinutePicker(minus: true, verb: "Take") { m in
                    let (u, n) = (kid.username, kid.name)
                    model.act { try await $0.adjustTime(username: u, name: n, minutes: -Int64(m)) }
                }
            }

            Section {
                Toggle(isWifi ? "Lock Wi-Fi off" : "Lock all computers", isOn: Binding(
                    get: { kid.lockedAll },
                    set: { on in lock(kid, computer: nil, on) }
                ))
                if !isWifi && !kid.lockedAll {
                    ForEach(computers, id: \.self) { host in
                        Toggle(host, isOn: Binding(
                            get: { kid.lockedOn.contains { $0.caseInsensitiveCompare(host) == .orderedSame } },
                            set: { on in lock(kid, computer: host, on) }
                        ))
                    }
                }
            } header: {
                Text("Keep locked")
            } footer: {
                Text(isWifi ? "The Wi-Fi stays off until you unlock it." : "Stays locked until you unlock it, whatever time is left.")
            }

            if !isWifi && !kid.lockedAll {
                Section {
                    Button("All Computers") { quickLock(kid, nil) }
                    ForEach(computers, id: \.self) { host in
                        Button(host) { quickLock(kid, host) }
                    }
                } header: {
                    Text("Quick lock")
                } footer: {
                    Text("Locks the screen once. Unlocking it again works as usual; nothing is kept locked and no time is taken.")
                }
            }

            if let w = kid.wifi {
                Section {
                    if w.passwordSet {
                        Button(w.enabled ? "Pause Wi-Fi Time" : "Start Wi-Fi Time") {
                            if !w.enabled && !kid.allowed { confirmWifi = true } else { setWifi(!w.enabled) }
                        }
                    }
                    if let url = URL(string: model.serverURL) {
                        Link(w.passwordSet ? "Router Settings in the Web UI" : "Set Up the Router in the Web UI", destination: url)
                    }
                } header: {
                    Text("Router")
                } footer: {
                    Text("With Wi-Fi time on, the server turns the router's Wi-Fi off when Wi-Fi is out of time, in downtime or locked, and back on when it's allowed.")
                }
                .confirmationDialog("Wi-Fi is out of time or in downtime, so this turns the Wi-Fi off now.", isPresented: $confirmWifi, titleVisibility: .visible) {
                    Button("Start Wi-Fi Time", role: .destructive) { setWifi(true) }
                }
            }
        }
        .disabled(model.busy)
    }

    private func lock(_ kid: ScreentimeKid, computer: String?, _ locked: Bool) {
        let (u, n, wifi) = (kid.username, kid.name, kid.wifi != nil)
        model.act { try await $0.setLock(username: u, name: n, computer: computer, locked: locked, wifi: wifi) }
    }

    private func quickLock(_ kid: ScreentimeKid, _ computer: String?) {
        let (u, n) = (kid.username, kid.name)
        model.act { try await $0.quickLock(username: u, name: n, computer: computer) }
    }

    private func setWifi(_ on: Bool) {
        model.act { try await $0.setWifiTime(enabled: on) }
    }
}

// MARK: downtime

private struct ScreenTimeDowntimeEditor: View {
    @Environment(ScreenTimeModel.self) private var model
    @Environment(\.dismiss) private var dismiss
    let kid: ScreentimeKid

    // The overview refreshes every 15 seconds. Keep a separate draft and
    // compare the original schedule before replacing the whole list.
    private struct Draft: Identifiable {
        let id = UUID()
        var window: ScreentimeDowntime
    }

    @State private var original: [ScreentimeDowntime]
    @State private var drafts: [Draft]
    @State private var failure: String?
    @State private var confirmWifi = false

    private var windows: [ScreentimeDowntime] { drafts.map(\.window) }

    init(kid: ScreentimeKid) {
        self.kid = kid
        _original = State(initialValue: kid.downtime)
        _drafts = State(initialValue: kid.downtime.map(Draft.init(window:)))
    }

    var body: some View {
        NavigationStack {
            Form {
                Section {
                    Text("Choose the days each window starts. An end time at or before the start runs into the next day.")
                    if kid.wifi?.enabled == true {
                        Label("Saving may turn Wi-Fi off immediately.", systemImage: "wifi.exclamationmark")
                            .foregroundStyle(.orange)
                    }
                } header: {
                    Text(kid.name)
                }
                ForEach($drafts) { $draft in
                    Section {
                        ScreenTimeDowntimeFields(window: $draft.window)
                        Button("Remove Downtime", role: .destructive) {
                            let id = draft.id
                            drafts.removeAll { $0.id == id }
                        }
                    }
                }
                Section {
                    Button("Add Downtime") {
                        drafts.append(Draft(window: ScreentimeDowntime(
                            days: ["Sun", "Mon", "Tue", "Wed", "Thu"], start: "21:00:00", end: "07:00:00"
                        )))
                    }
                    .disabled(windows.count >= 50)
                }
                if kid.downtime != original {
                    Section {
                        Text("Downtime changed elsewhere. Reload to discard your edits and use the latest schedule.")
                        Button("Reload Downtime") {
                            original = kid.downtime
                            drafts = original.map(Draft.init(window:))
                        }
                    }
                }
            }
            .navigationTitle("Downtime")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .cancellationAction) { Button("Cancel") { dismiss() } }
                ToolbarItem(placement: .confirmationAction) {
                    if model.busy {
                        ProgressView()
                    } else {
                        Button("Save") {
                            if kid.wifi?.enabled == true { confirmWifi = true } else { save() }
                        }
                        .disabled(windows == original || kid.downtime != original || windows.contains { !ScreenTimeDowntimeFields.valid($0) })
                    }
                }
            }
            .disabled(model.busy)
            .interactiveDismissDisabled(model.busy || windows != original)
            .confirmationDialog("Saving downtime may turn Wi-Fi off now.", isPresented: $confirmWifi, titleVisibility: .visible) {
                Button("Save Downtime", role: .destructive) { save() }
            }
            .alert("Couldn't Save Downtime", isPresented: Binding(
                get: { failure != nil }, set: { if !$0 { failure = nil } }
            )) { Button("OK") {} } message: { Text(failure ?? "") }
        }
    }

    private func save() {
        guard kid.downtime == original, !model.busy else { return }
        Task {
            failure = await model.saveDowntime(username: kid.username, windows: windows)
            if failure == nil { dismiss() }
        }
    }
}

private struct ScreenTimeDowntimeFields: View {
    @Binding var window: ScreentimeDowntime
    private static let days = ["Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"]

    // Server times are wall-clock readings. Use a fixed zone so travel
    // and daylight-saving transitions never shift a scheduled hour.
    private static let clock: DateFormatter = {
        let formatter = DateFormatter()
        formatter.locale = Locale(identifier: "en_US_POSIX")
        formatter.timeZone = .gmt
        formatter.dateFormat = "HH:mm:ss"
        return formatter
    }()

    var body: some View {
        Menu {
            ForEach(Self.days, id: \.self) { day in
                Toggle(day, isOn: Binding(
                    get: { window.days.contains(day) },
                    set: { selected in
                        if selected { window.days.append(day) } else { window.days.removeAll { $0 == day } }
                    }
                ))
            }
        } label: {
            let selected = Self.days.filter { window.days.contains($0) }
            LabeledContent("Starts on", value: selected.isEmpty ? "Select days" : selected.joined(separator: ", "))
        }
        .menuActionDismissBehavior(.disabled)
        if window.days.isEmpty {
            Text("Select at least one day.").foregroundStyle(.red)
        }
        picker("Start", $window.start)
        picker("End", $window.end)
    }

    private static func reading(_ time: String) -> Date? {
        let value = time.count == 5 ? time + ":00" : String(time.prefix(8))
        return clock.date(from: value)
    }

    static func valid(_ window: ScreentimeDowntime) -> Bool {
        !window.days.isEmpty && reading(window.start) != nil && reading(window.end) != nil
    }

    @ViewBuilder
    private func picker(_ title: String, _ time: Binding<String>) -> some View {
        if let date = Self.reading(time.wrappedValue) {
            DatePicker(title, selection: Binding(
                get: { Self.reading(time.wrappedValue) ?? date },
                set: { time.wrappedValue = Self.clock.string(from: $0) }
            ), displayedComponents: .hourAndMinute)
            .environment(\.timeZone, .gmt)
        } else {
            Text("Invalid \(title.lowercased()) time: \(time.wrappedValue). Remove this window and add it again.")
                .foregroundStyle(.red)
        }
    }
}

// MARK: amounts

/// The web UI's minute picker: (No) +15 +30 +45 +60 Custom.
struct ScreenTimeMinutePicker: View {
    var withNo = false
    var suggested: UInt32? = nil
    var minus = false
    let verb: String
    let pick: (UInt32) -> Void
    @State private var askCustom = false
    @State private var custom = ""

    var body: some View {
        let sign = minus ? "−" : "+"
        HStack(spacing: 6) {
            if withNo {
                chip("No", role: .destructive) { pick(0) }
            }
            ForEach(screentimePresets(), id: \.self) { m in
                chip("\(sign)\(m)", prominent: suggested == m) { pick(m) }
            }
            chip("Custom") { custom = ""; askCustom = true }
        }
        .alert(minus ? "Take time away" : "\(verb) time", isPresented: $askCustom) {
            TextField("Minutes", text: $custom).keyboardType(.numberPad)
            Button(verb) {
                if let m = screentimeCustomMinutes(text: custom) { pick(m) }
            }
            Button("Cancel", role: .cancel) {}
        } message: {
            Text("Minutes, 1 to 1440.")
        }
    }

    @ViewBuilder
    private func chip(_ title: String, role: ButtonRole? = nil, prominent: Bool = false, action: @escaping () -> Void) -> some View {
        let b = Button(role: role, action: action) {
            Text(title).font(.subheadline.weight(.medium)).monospacedDigit().lineLimit(1).minimumScaleFactor(0.7)
                .frame(maxWidth: .infinity)
        }
        .controlSize(.small)
        .buttonBorderShape(.capsule)
        if prominent { b.buttonStyle(.borderedProminent) } else { b.buttonStyle(.bordered) }
    }
}

enum ScreenTimeFormat {
    /// "6:04 PM" today, "Tue 6:04 PM" otherwise, from the server's RFC 3339.
    static func time(_ iso: String) -> String {
        let f = ISO8601DateFormatter()
        f.formatOptions = [.withInternetDateTime, .withFractionalSeconds]
        guard let date = f.date(from: iso) ?? ISO8601DateFormatter().date(from: iso) else { return "" }
        if Calendar.current.isDateInToday(date) { return date.formatted(date: .omitted, time: .shortened) }
        return date.formatted(.dateTime.weekday(.abbreviated).hour().minute())
    }
}

// MARK: sign in

struct ScreenTimeSignIn: View {
    @Environment(ScreenTimeModel.self) private var model
    @Environment(\.subApp) private var subApp
    /// Face ID was offered by itself once (after that, the button).
    @State private var asked = false
    @State private var password = ""
    @State private var server = ""
    @State private var error: String?

    var body: some View {
        Form {
            Section {
                VStack(spacing: 8) {
                    Image(uiImage: SubAppID.screentime.icon).resizable().frame(width: 72, height: 72).clipShape(IconShape())
                    Text("Sign in to Screen Time").font(.title2.bold())
                    Text("The family's screen time and Wi-Fi.").font(.subheadline).foregroundStyle(.secondary)
                }
                .frame(maxWidth: .infinity)
                .listRowBackground(Color.clear)
            }
            if model.savedLogin {
                Section {
                    SavedLoginButton(busy: model.busy) { unlock() }
                } footer: {
                    Button("Forget Saved Password", role: .destructive) { Task { await model.signOut(forget: true) } }
                        .font(.footnote)
                }
            }
            Section {
                SecureField("Admin password", text: $password).textContentType(.password).onSubmit(submit)
            } footer: {
                if let error { Text(error).foregroundStyle(.red) } else { Text("Saved in this iPhone's Keychain; \(SavedLogin.biometryName) signs you back in.") }
            }
            Section {
                Button(action: submit) {
                    Group { if model.busy { ProgressView() } else { Text("Sign In").bold() } }.frame(maxWidth: .infinity)
                }
                .buttonStyle(.borderedProminent).controlSize(.large)
                .disabled(password.isEmpty || model.busy)
                .listRowBackground(Color.clear).listRowInsets(EdgeInsets())
            }
            Section {
                TextField("Server", text: $server)
                    .keyboardType(.URL).textInputAutocapitalization(.never).autocorrectionDisabled()
            } header: {
                Text("Server")
            } footer: {
                Text("Away from home, connect the VPN first.")
            }
        }
        .onAppear { if server.isEmpty { server = model.serverURL } }
        // Opening Screen Time with a saved password goes straight to Face ID.
        .task(id: subApp?.isActive ?? true) {
            guard subApp?.isActive ?? true, model.savedLogin, model.autoUnlock, !asked else { return }
            asked = true
            unlock()
        }
    }

    private func unlock() {
        Task { error = await model.unlock() }
    }

    private func submit() {
        Task {
            error = await model.signIn(password: password, server: server)
            if error == nil { password = "" }
        }
    }
}
