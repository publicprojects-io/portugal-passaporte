// swift-tools-version:5.9
import PackageDescription

let package = Package(
    name: "portugal-passaporte-with-swift",
    platforms: [.macOS(.v10_15), .iOS(.v13), .tvOS(.v13), .watchOS(.v6)],
    products: [
        .library(name: "PublicProjectsPortugalPassaporte", targets: ["PublicProjectsPortugalPassaporte"]),
    ],
    targets: [
        .target(name: "PublicProjectsPortugalPassaporte", path: "implementations/swift/Sources/PublicProjectsPortugalPassaporte"),
        .testTarget(name: "PublicProjectsPortugalPassaporteTests", dependencies: ["PublicProjectsPortugalPassaporte"], path: "implementations/swift/Tests/PublicProjectsPortugalPassaporteTests"),
    ]
)
