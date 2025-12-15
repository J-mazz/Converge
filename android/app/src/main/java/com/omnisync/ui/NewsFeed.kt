package com.omnisync.ui

import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Text
import androidx.compose.material3.icons.Icons
import androidx.compose.material3.icons.filled.Settings
import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp

// UI model mirror of core::Article for scaffolding.
data class ArticleUi(
    val title: String,
    val url: String,
    val source: String,
)

@Composable
fun NewsFeed(
    articles: List<ArticleUi>,
    onOpenPreferences: () -> Unit,
) {
    Row(modifier = Modifier.fillMaxWidth().padding(12.dp)) {
        Text(
            text = "News",
            style = MaterialTheme.typography.titleLarge,
            modifier = Modifier.weight(1f)
        )
        IconButton(onClick = onOpenPreferences) {
            Icon(Icons.Default.Settings, contentDescription = "Customizable Preferences")
        }
    }

    LazyColumn {
        items(articles) { a ->
            Text(
                text = "${a.source}: ${a.title}",
                modifier = Modifier.padding(horizontal = 12.dp, vertical = 8.dp)
            )
        }
    }
}
