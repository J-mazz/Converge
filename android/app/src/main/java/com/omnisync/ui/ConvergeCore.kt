package com.omnisync.ui

import androidx.annotation.MainThread

/**
 * Small Kotlin wrapper around the JNI bridge.
 *
 * Owns a native ConvergeAppController instance (opaque pointer stored as Long).
 */
class ConvergeCore(private val storagePath: String) {
    private var handle: Long = 0L

    /** Must be called from main thread in typical Android lifecycles. */
    @MainThread
    fun start(onState: (String) -> Unit) {
        if (handle != 0L) return

        ConvergeNative.setListener(onState)

        handle = ConvergeNative.nativeCreate()
        ConvergeNative.nativeInitialize(handle, storagePath)
        ConvergeNative.nativeObserve(handle)

        // Ensure UI has something immediately.
        runCatching { onState(ConvergeNative.nativeLastStateJson(handle)) }
    }

    fun dispatchAction(actionJson: String) {
        val h = handle
        if (h == 0L) return
        ConvergeNative.nativeDispatch(h, actionJson)
    }

    fun dispatchUserQuery(text: String, requestId: String? = null) {
        val rid = requestId?.replace("\"", "")
        val json = if (rid.isNullOrBlank()) {
            "{\"type\":\"USER_QUERY\",\"payload\":\"${escapeJson(text)}\"}"
        } else {
            "{\"type\":\"USER_QUERY\",\"payload\":\"${escapeJson(text)}\",\"request_id\":\"${escapeJson(rid)}\"}"
        }
        dispatchAction(json)
    }

    /** Call from lifecycle onCleared/onDestroy. */
    @MainThread
    fun stop() {
        val h = handle
        if (h != 0L) {
            runCatching { ConvergeNative.nativeDestroy(h) }
        }
        handle = 0L
        ConvergeNative.setListener(null)
    }

    private fun escapeJson(s: String): String {
        return buildString(s.length + 8) {
            for (c in s) {
                when (c) {
                    '\\' -> append("\\\\")
                    '"' -> append("\\\"")
                    '\n' -> append("\\n")
                    '\r' -> append("\\r")
                    '\t' -> append("\\t")
                    else -> append(c)
                }
            }
        }
    }
}
