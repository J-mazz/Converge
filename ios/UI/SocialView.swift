import SwiftUI

struct SocialView: View {
    var body: some View {
        Text("Social (scaffold)")
            .navigationTitle("Social")
            .toolbar {
                ToolbarItem(placement: .navigationBarTrailing) {
                    Menu {
                        Button("X") {}
                        Button("LinkedIn") {}
                        Button("Indeed") {}
                        Button("Facebook") {}
                        Button("Instagram") {}
                        Button("Reddit") {}
                    } label: {
                        Text("Menu")
                    }
                }
            }
    }
}
