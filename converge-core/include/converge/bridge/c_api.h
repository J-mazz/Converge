#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Opaque handle for native bindings (JNI / Obj-C++).
typedef struct ConvergeAppController ConvergeAppController;

typedef void (*ConvergeStateCallback)(const char* json_state, void* user_data);

ConvergeAppController* converge_app_controller_create();
void converge_app_controller_destroy(ConvergeAppController* controller);

void converge_app_controller_initialize(ConvergeAppController* controller, const char* storage_path);
void converge_app_controller_observe_state(ConvergeAppController* controller,
                                          ConvergeStateCallback cb,
                                          void* user_data);
void converge_app_controller_dispatch_action(ConvergeAppController* controller, const char* action_json);

const char* converge_app_controller_last_state_json(ConvergeAppController* controller);

#ifdef __cplusplus
}
#endif
