package com.omnisync.ui

import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.DropdownMenu
import androidx.compose.material3.DropdownMenuItem
import androidx.compose.material3.FloatingActionButton
import androidx.compose.material3.Icon
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Scaffold
import androidx.compose.material3.Text
import androidx.compose.material3.icons.Icons
import androidx.compose.material3.icons.filled.Add
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier

@Composable
fun SocialDashboard() {
    var expanded by remember { mutableStateOf(false) }

    val platforms = listOf("X", "LinkedIn", "Indeed", "Facebook", "Instagram", "Reddit")

    Scaffold(
        floatingActionButton = {
            Box {
                FloatingActionButton(onClick = { expanded = true }) {
                    Icon(Icons.Default.Add, contentDescription = "Connect")
                }

                DropdownMenu(expanded = expanded, onDismissRequest = { expanded = false }) {
                    platforms.forEach { p ->
                        DropdownMenuItem(
                            text = { Text(p) },
                            onClick = {
                                expanded = false
                                // TODO: trigger native OAuth flow per platform.
                            }
                        )
                    }
                }
            }
        }
    ) { padding ->
        Text(
            text = "Social Dashboard (scaffold)",
            style = MaterialTheme.typography.titleLarge,
            modifier = Modifier.padding(padding)
        )
    }
}
