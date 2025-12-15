package com.omnisync.ui

import android.app.Application
import androidx.lifecycle.AndroidViewModel
import androidx.lifecycle.viewModelScope
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.launch

/**
 * Compose-friendly ViewModel that exposes the Phase 5 JSON state snapshot.
 *
 * This intentionally keeps the UI model as raw JSON for now to avoid a large
 * Kotlin schema/DTO layer until the contract stabilizes.
 */
class ConvergeViewModel(app: Application) : AndroidViewModel(app) {

    private val _stateJson = MutableStateFlow("{}")
    val stateJson: StateFlow<String> = _stateJson

    private val core = ConvergeCore(storagePath = app.filesDir.absolutePath)

    init {
        core.start { json ->
            // Callback arrives on main thread (ConvergeNative hops to main).
            viewModelScope.launch {
                _stateJson.value = json
            }
        }
    }

    fun sendUserQuery(text: String) {
        core.dispatchUserQuery(text)
    }

    override fun onCleared() {
        core.stop()
        super.onCleared()
    }
}
