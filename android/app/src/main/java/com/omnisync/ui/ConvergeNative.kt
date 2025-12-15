package com.omnisync.ui

import android.os.Handler
import android.os.Looper

/**
 * Phase 5 native bridge surface for Android.
 *
 * Design goal: keep JNI methods few and generic:
 * - dispatch JSON actions
 * - observe JSON state snapshots
 *
 * Threading: native callbacks may arrive on any thread; we hop to main.
 */
object ConvergeNative {
    init {
        // Scaffold note: your Android Studio project must build and load a library that
        // contains the JNI symbols in android/app/src/main/cpp/native-lib.cpp.
        // Example library name: "converge_jni".
        // If you keep the older OmniSync scaffold, you may have a different name.
        try {
            System.loadLibrary("converge_jni")
        } catch (_: Throwable) {
            // Allow UI preview / scaffold compilation without native.
        }
    }

    private val mainHandler = Handler(Looper.getMainLooper())

    @Volatile
    private var listener: ((String) -> Unit)? = null

    fun setListener(l: ((String) -> Unit)?) {
        listener = l
    }

    external fun nativeCreate(): Long
    external fun nativeDestroy(handle: Long)
    external fun nativeInitialize(handle: Long, storagePath: String)
    external fun nativeDispatch(handle: Long, actionJson: String)
    external fun nativeLastStateJson(handle: Long): String
    external fun nativeObserve(handle: Long)

    /** Called from JNI. Do not rename without updating JNI signature lookup. */
    @JvmStatic
    fun onStateFromNative(jsonState: String) {
        val l = listener ?: return
        // Always hop to main thread before touching any Compose state.
        if (Looper.myLooper() == Looper.getMainLooper()) {
            l(jsonState)
        } else {
            mainHandler.post { l(jsonState) }
        }
    }
}
