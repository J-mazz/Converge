plugins {
    id("com.android.application")
    id("org.jetbrains.kotlin.android")
}

android {
    namespace = "com.omnisync"
    compileSdk = 34

    // Keep this aligned with the Android Studio installed NDK.
    // (If you prefer, you can also set this in local.properties.)
    ndkVersion = "26.3.11579264"

    defaultConfig {
        applicationId = "com.omnisync"
        minSdk = 26
        targetSdk = 34
        versionCode = 1
        versionName = "0.1"

        // Build converge_jni for common dev ABIs.
        ndk {
            abiFilters += listOf("arm64-v8a", "x86_64")
        }

        externalNativeBuild {
            cmake {
                // converge_jni is the library loaded by ConvergeNative.
                targets += "converge_jni"
                // Keep flags conservative; the converge-core CMake sets C++20 features.
                cppFlags += listOf("-std=c++20")
            }
        }
    }

    buildFeatures {
        compose = true
    }

    composeOptions {
        kotlinCompilerExtensionVersion = "1.5.14"
    }

    kotlinOptions {
        jvmTarget = "17"
    }

    packaging {
        resources {
            excludes += "/META-INF/{AL2.0,LGPL2.1}"
        }
    }

    externalNativeBuild {
        cmake {
            path = file("src/main/cpp/CMakeLists.txt")
            version = "3.22.1"
        }
    }
}

dependencies {
    val composeBom = platform("androidx.compose:compose-bom:2024.06.00")
    implementation(composeBom)

    implementation("androidx.activity:activity-compose:1.9.0")
    implementation("androidx.compose.ui:ui")
    implementation("androidx.compose.material3:material3")
    implementation("androidx.compose.ui:ui-tooling-preview")

    implementation("androidx.lifecycle:lifecycle-viewmodel-compose:2.8.2")
    implementation("androidx.lifecycle:lifecycle-runtime-ktx:2.8.2")

    // ConvergeViewModel uses StateFlow.
    implementation("org.jetbrains.kotlinx:kotlinx-coroutines-android:1.8.1")

    debugImplementation("androidx.compose.ui:ui-tooling")
}

// NOTE:
// This module now builds a shared library named "converge_jni" via CMake.
