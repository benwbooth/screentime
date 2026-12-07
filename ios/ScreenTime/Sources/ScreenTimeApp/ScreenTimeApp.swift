import AcornKit
import ScreenTimeUI
import SwiftUI
import UIKit

@main
struct ScreenTimeStandaloneApp: App {
    @UIApplicationDelegateAdaptor(AppDelegate.self) private var delegate

    var body: some Scene {
        WindowGroup {
            ScreenTimeView()
        }
    }
}

final class AppDelegate: NSObject, UIApplicationDelegate {
    func application(_ application: UIApplication, didFinishLaunchingWithOptions launchOptions: [UIApplication.LaunchOptionsKey: Any]? = nil) -> Bool {
        MainActor.assumeIsolated { ScreenTimeAlerts.install() }
        return true
    }
}
