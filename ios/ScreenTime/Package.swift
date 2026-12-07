// swift-tools-version: 6.2

import PackageDescription

let simulator = Context.environment["ACORN_PLATFORM"] == "simulator"
let rustLib = Context.packageDirectory + "/rust/target/" + (simulator ? "aarch64-apple-ios-sim" : "aarch64-apple-ios") + "/release"

let package = Package(
    name: "ScreenTime",
    platforms: [
        .iOS("26.1"),
        .macOS(.v15),
    ],
    products: [
        .library(name: "ScreenTime", targets: ["ScreenTimeApp"]),
        .library(name: "ScreenTimeUI", targets: ["ScreenTimeUI"]),
    ],
    dependencies: [
        .package(path: "../../../acorn/AcornKit"),
    ],
    targets: [
        .target(
            name: "ScreenTimeApp",
            dependencies: ["ScreenTimeUI", "AcornKit"],
            swiftSettings: [.swiftLanguageMode(.v5)],
            linkerSettings: [
                .unsafeFlags(["-L", rustLib]),
                .linkedLibrary("screentime_ios"),
                .linkedFramework("Security"),
                .linkedFramework("CoreFoundation"),
            ]
        ),
        .target(
            name: "ScreenTimeUI",
            dependencies: ["AcornKit", "ScreenTimeClient"],
            swiftSettings: [.swiftLanguageMode(.v5)]
        ),
        .target(
            name: "ScreenTimeClient",
            dependencies: ["ScreenTimeClientFFI"],
            swiftSettings: [.swiftLanguageMode(.v5)]
        ),
        .target(name: "ScreenTimeClientFFI"),
    ]
)
