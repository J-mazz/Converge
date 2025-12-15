#include "converge/bridge/c_api.h"

#if CONVERGE_USE_MODULES
import converge.bridge.app_controller;
#else
#include "converge/bridge/app_controller.hpp"
#endif

#include <memory>
#include <mutex>
#include <string>

struct ConvergeAppController {
  converge::bridge::AppController impl;
  std::string last_state_cache;
  ConvergeStateCallback c_cb = nullptr;
  void* c_cb_user_data = nullptr;
  std::mutex mu;
};

ConvergeAppController* converge_app_controller_create() {
  return new ConvergeAppController();
}

void converge_app_controller_destroy(ConvergeAppController* controller) {
  if (controller) {
    std::lock_guard<std::mutex> lock(controller->mu);
    controller->c_cb = nullptr;
    controller->c_cb_user_data = nullptr;
  }
  delete controller;
}

void converge_app_controller_initialize(ConvergeAppController* controller, const char* storage_path) {
  if (!controller) return;
  controller->impl.initialize(storage_path ? std::string(storage_path) : std::string());
}

void converge_app_controller_observe_state(ConvergeAppController* controller,
                                          ConvergeStateCallback cb,
                                          void* user_data) {
  if (!controller) return;

  {
    std::lock_guard<std::mutex> lock(controller->mu);
    controller->c_cb = cb;
    controller->c_cb_user_data = user_data;
  }

  controller->impl.observe_state([controller](const std::string& json_state) {
    ConvergeStateCallback cb_local = nullptr;
    void* ud_local = nullptr;
    {
      std::lock_guard<std::mutex> lock(controller->mu);
      cb_local = controller->c_cb;
      ud_local = controller->c_cb_user_data;
    }
    if (cb_local) {
      cb_local(json_state.c_str(), ud_local);
    }
  });
}

void converge_app_controller_dispatch_action(ConvergeAppController* controller, const char* action_json) {
  if (!controller) return;
  controller->impl.dispatch_action(action_json ? std::string(action_json) : std::string("{}"));
}

const char* converge_app_controller_last_state_json(ConvergeAppController* controller) {
  if (!controller) return "";
  {
    std::lock_guard<std::mutex> lock(controller->mu);
    controller->last_state_cache = controller->impl.last_state_json();
    return controller->last_state_cache.c_str();
  }
}
