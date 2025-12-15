import SwiftUI

// Interface for interacting with the local knowledge-dense model.
struct AgentView: View {
    @State private var input: String = ""
    @StateObject private var vm = ConvergeViewModel()

    var body: some View {
        VStack(alignment: .leading, spacing: 12) {
            Text("Agent")
                .font(.title2)

            TextField("Ask OmniSync", text: $input)
                .textFieldStyle(.roundedBorder)

            Button("Send") {
                vm.sendUserQuery(input)
            }

            Text(vm.stateJson)
                .frame(maxWidth: .infinity, alignment: .leading)

            Spacer()
        }
        .padding(12)
        .navigationTitle("Assistant")
    }
}
