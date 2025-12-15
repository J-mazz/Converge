#pragma once

#if CONVERGE_USE_MODULES
import converge.bridge.app_controller;
#else

#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace converge::graph {
class GraphEngine;
struct AgentContext;
} // namespace converge::graph

namespace converge::bridge {

// Callback invoked when the shared C++ core publishes a new UI state snapshot.
// IMPORTANT: callbacks may originate on background threads; native layers MUST
// hop to the main thread before touching UI.
using StateCallback = std::function<void(const std::string& json_state)>;

// A minimal controller that turns UI actions into GraphEngine executions and
// emits JSON state snapshots for reactive UI.
//
// Bridge contract (Phase 5):
// - UI -> Core: action JSON object. Required: {"type":...}
//   - USER_QUERY: {"type":"USER_QUERY","payload":"...", "request_id":"..."?}
//   - UPLOAD_DOCUMENT: {"type":"UPLOAD_DOCUMENT","filename":"...","bytes_base64":"...", "mime_type":"..."?, "request_id":"..."?}
// - Core -> UI: state JSON snapshot object containing at least:
//   - schema_version (int)
//   - revision (monotonic uint)
//   - error { code, message }
//   - messages[]
class AppController {
public:
  AppController();
  ~AppController();

  AppController(const AppController&) = delete;
  AppController& operator=(const AppController&) = delete;

  // Initialize with a storage path (e.g., app sandbox directory).
  void initialize(const std::string& storage_path);

  // Subscribe to state changes.
  void observe_state(StateCallback cb);

  // UI -> Core: JSON actions.
  // Example: {"type":"USER_QUERY","payload":"show my balance"}
  void dispatch_action(const std::string& action_json);

  // For tests/debugging.
  std::string last_state_json() const;

private:
  void rebuild_engine_if_needed_locked();
  std::string build_state_snapshot_locked() const;

  // internal helper: executes graph for a prepared context and updates UI state.
  void run_intent_and_update_locked(converge::graph::AgentContext& ctx);

private:
  mutable std::mutex mu_;

  std::unique_ptr<converge::graph::GraphEngine> engine_;
  std::string storage_path_;
  StateCallback ui_notifier_;

  // Very small state store for Phase 5.
  struct Message {
    std::string id;
    std::string role; // "user" | "assistant" | "system"
    std::string text;
    std::uint64_t timestamp = 0;
  };

  std::vector<Message> messages_;
  bool initialized_ = false;

  static constexpr int kSchemaVersion = 1;
  std::uint64_t revision_ = 0;

  struct ErrorInfo {
    std::string code;
    std::string message;
  };

  struct LastAction {
    std::string type;
    std::string request_id;
    std::uint64_t client_timestamp = 0;
  };

  ErrorInfo last_error_;
  LastAction last_action_;

  // Domain snapshots (strings already encoded as JSON where applicable).
  std::string news_feed_json_;
  std::string extracted_events_json_;
  std::string llm_inferred_events_json_;

  std::string finance_status_;
  int accounts_count_ = 0;

  std::string social_status_;
  std::string social_available_platforms_;

  std::string last_state_json_;
};

} // namespace converge::bridge

#endif
