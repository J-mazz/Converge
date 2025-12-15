package com.omnisync.ui

import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Card
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp

data class AccountUi(
    val institution: String,
    val name: String,
    val balance: Double,
    val currency: String,
)

@Composable
fun FinanceHub(
    accounts: List<AccountUi>,
    creditScoreText: String,
) {
    Column(modifier = Modifier.padding(12.dp)) {
        Text(text = "Finance", style = MaterialTheme.typography.titleLarge)

        accounts.forEach { acct ->
            Card(modifier = Modifier.fillMaxWidth().padding(top = 8.dp)) {
                Column(modifier = Modifier.padding(12.dp)) {
                    Text(text = "${acct.institution} — ${acct.name}")
                    Text(text = "Balance: ${acct.balance} ${acct.currency}")
                }
            }
        }

        Card(modifier = Modifier.fillMaxWidth().padding(top = 12.dp)) {
            Column(modifier = Modifier.padding(12.dp)) {
                Text(text = "Credit Monitor")
                Text(text = creditScoreText)
            }
        }
    }
}
