package com.omnisync.ui

object NativeCore {
    init {
        // In a real Android Studio project, ensure the library name matches your CMake/Gradle config.
        System.loadLibrary("omnisync_core")
    }

    external fun handleQuery(query: String): String
}
