#include <jni.h>

#include <string>

// Phase 5 bridge (Converge) JNI wrapper.
// NOTE: This file is a scaffold. Wiring this into an Android Studio build requires
// an NDK/CMake setup that includes converge-core headers/sources and links the
// converge bridge library.
#include "converge/bridge/c_api.h"

#include <mutex>

namespace {

static JavaVM* g_vm = nullptr;
static std::mutex g_cb_mu;
static jclass g_converge_class = nullptr;     // Global ref
static jmethodID g_on_state_mid = nullptr;    // static void onStateFromNative(String)

static JNIEnv* attach_current_thread() {
  if (!g_vm) return nullptr;
  JNIEnv* env = nullptr;
  const jint get_env = g_vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6);
  if (get_env == JNI_OK) return env;
  if (get_env == JNI_EDETACHED) {
    if (g_vm->AttachCurrentThread(reinterpret_cast<void**>(&env), nullptr) != JNI_OK) {
      return nullptr;
    }
    return env;
  }
  return nullptr;
}

static void converge_state_cb(const char* json_state, void* /*user_data*/) {
  std::lock_guard<std::mutex> lock(g_cb_mu);
  if (!g_converge_class || !g_on_state_mid) return;

  JNIEnv* env = attach_current_thread();
  if (!env) return;

  jstring jstate = env->NewStringUTF(json_state ? json_state : "{}");
  env->CallStaticVoidMethod(g_converge_class, g_on_state_mid, jstate);
  env->DeleteLocalRef(jstate);

  // Defensive: clear any exception thrown by Kotlin callback so we don't crash native.
  if (env->ExceptionCheck()) {
    env->ExceptionClear();
  }
}

} // namespace

extern "C" JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM* vm, void* /*reserved*/) {
  g_vm = vm;
  return JNI_VERSION_1_6;
}

extern "C" JNIEXPORT jlong JNICALL
Java_com_omnisync_ui_ConvergeNative_nativeCreate(JNIEnv* /*env*/, jobject /*thiz*/) {
  auto* c = converge_app_controller_create();
  return reinterpret_cast<jlong>(c);
}

extern "C" JNIEXPORT void JNICALL
Java_com_omnisync_ui_ConvergeNative_nativeDestroy(JNIEnv* /*env*/, jobject /*thiz*/, jlong handle) {
  auto* c = reinterpret_cast<ConvergeAppController*>(handle);
  converge_app_controller_destroy(c);
}

extern "C" JNIEXPORT void JNICALL
Java_com_omnisync_ui_ConvergeNative_nativeInitialize(JNIEnv* env, jobject /*thiz*/, jlong handle, jstring storagePath) {
  auto* c = reinterpret_cast<ConvergeAppController*>(handle);
  const char* p = storagePath ? env->GetStringUTFChars(storagePath, nullptr) : nullptr;
  converge_app_controller_initialize(c, p ? p : "");
  if (storagePath && p) env->ReleaseStringUTFChars(storagePath, p);
}

extern "C" JNIEXPORT void JNICALL
Java_com_omnisync_ui_ConvergeNative_nativeDispatch(JNIEnv* env, jobject /*thiz*/, jlong handle, jstring actionJson) {
  auto* c = reinterpret_cast<ConvergeAppController*>(handle);
  const char* a = actionJson ? env->GetStringUTFChars(actionJson, nullptr) : nullptr;
  converge_app_controller_dispatch_action(c, a ? a : "{}");
  if (actionJson && a) env->ReleaseStringUTFChars(actionJson, a);
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_omnisync_ui_ConvergeNative_nativeLastStateJson(JNIEnv* env, jobject /*thiz*/, jlong handle) {
  auto* c = reinterpret_cast<ConvergeAppController*>(handle);
  const char* s = converge_app_controller_last_state_json(c);
  return env->NewStringUTF(s ? s : "{}");
}

extern "C" JNIEXPORT void JNICALL
Java_com_omnisync_ui_ConvergeNative_nativeObserve(JNIEnv* env, jobject /*thiz*/, jlong handle) {
  // Cache callback target (Kotlin static method) once.
  std::lock_guard<std::mutex> lock(g_cb_mu);

  if (!g_converge_class) {
    jclass local = env->FindClass("com/omnisync/ui/ConvergeNative");
    if (!local) {
      if (env->ExceptionCheck()) env->ExceptionClear();
      return;
    }
    g_converge_class = reinterpret_cast<jclass>(env->NewGlobalRef(local));
    env->DeleteLocalRef(local);
  }

  if (!g_on_state_mid) {
    g_on_state_mid = env->GetStaticMethodID(g_converge_class, "onStateFromNative", "(Ljava/lang/String;)V");
    if (!g_on_state_mid) {
      if (env->ExceptionCheck()) env->ExceptionClear();
      return;
    }
  }

  auto* c = reinterpret_cast<ConvergeAppController*>(handle);
  converge_app_controller_observe_state(c, &converge_state_cb, nullptr);
}
