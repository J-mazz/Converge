import SwiftUI

struct AccountViewModel: Identifiable {
    let id: String
    let institution: String
    let name: String
    let balance: Double
}

struct FinanceView: View {
    let accounts: [AccountViewModel]
    let creditScoreText: String

    var body: some View {
        List {
            Section("Accounts") {
                ForEach(accounts) { a in
                    VStack(alignment: .leading) {
                        Text("\(a.institution) — \(a.name)")
                        Text("Balance: \(a.balance)")
                            .font(.subheadline)
                            .foregroundStyle(.secondary)
                    }
                }
            }

            Section("Credit Score") {
                Text(creditScoreText)
            }
        }
        .navigationTitle("Finance")
    }
}
