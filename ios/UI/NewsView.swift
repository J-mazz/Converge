import SwiftUI

struct ArticleViewModel: Identifiable {
    let id: String
    let title: String
    let source: String
}

struct NewsView: View {
    let articles: [ArticleViewModel]
    @State private var showingPreferences = false

    var body: some View {
        ScrollView {
            VStack(alignment: .leading, spacing: 12) {
                ForEach(articles) { a in
                    Text("\(a.source): \(a.title)")
                        .frame(maxWidth: .infinity, alignment: .leading)
                }
            }
            .padding(12)
        }
        .navigationTitle("News")
        .toolbar {
            ToolbarItem(placement: .navigationBarTrailing) {
                Button("Preferences") {
                    showingPreferences = true
                }
            }
        }
        .sheet(isPresented: $showingPreferences) {
            Text("RSS Preferences (scaffold)")
                .padding(20)
        }
    }
}
