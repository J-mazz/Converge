import Foundation

/// SwiftUI-friendly ViewModel for Phase 5 bridge.
///
/// Keeps the UI binding surface as raw JSON until the contract stabilizes.
final class ConvergeViewModel: ObservableObject {
    @Published var stateJson: String = "{}"

    private let bridge = ConvergeBridge()

    init() {
        // In a real iOS app, use the app sandbox directory.
        let storagePath = NSTemporaryDirectory()
        bridge.initialize(withStoragePath: storagePath)

        bridge.observeState { [weak self] json in
            self?.stateJson = json
        }
    }

    func sendUserQuery(_ text: String) {
        bridge.dispatchUserQuery(text)
    }
}
