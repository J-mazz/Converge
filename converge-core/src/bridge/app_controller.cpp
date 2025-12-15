#if CONVERGE_USE_MODULES
module;

#include <chrono>
#include <random>
#include <sstream>

#if CONVERGE_BRIDGE_WITH_NLOHMANN
#include <nlohmann/json.hpp>
#endif

module converge.bridge.app_controller;

import converge.bridge.base64;
import converge.graph.context;
import converge.graph.graph_engine;
import converge.graph.model_factory;
import converge.nodes.core_nodes;
import converge.nodes.domain_nodes;
import converge.nodes.ingestion_nodes;
#else
#include "converge/bridge/app_controller.hpp"

#include "converge/bridge/base64.hpp"

#include "converge/graph/context.hpp"
#include "converge/graph/graph_engine.hpp"
#include "converge/graph/model_factory.hpp"

#include "converge/nodes/core_nodes.hpp"
#include "converge/nodes/domain_nodes.hpp"
#include "converge/nodes/ingestion_nodes.hpp"

#include <chrono>
#include <random>
#include <sstream>

#if CONVERGE_BRIDGE_WITH_NLOHMANN
#include <nlohmann/json.hpp>
#endif
#endif

namespace converge::bridge {

#if CONVERGE_BRIDGE_WITH_NLOHMANN
using json = nlohmann::json;
#endif

namespace {

std::uint64_t now_epoch_seconds() {
  using namespace std::chrono;
  return static_cast<std::uint64_t>(duration_cast<seconds>(system_clock::now().time_since_epoch()).count());
}

std::string random_id() {
  static thread_local std::mt19937_64 rng{std::random_device{}()};
  std::ostringstream oss;
  oss << std::hex << rng();
  return oss.str();
}

std::string safe_get_string(const converge::graph::AgentContext& ctx, const std::string& key) {
  if (auto v = ctx.get<std::string>(key)) {
    return *v;
  }
  return {};
}

int safe_get_int(const converge::graph::AgentContext& ctx, const std::string& key) {
  if (auto v = ctx.get<int>(key)) {
    return *v;
  }
  return 0;
}

#if !CONVERGE_BRIDGE_WITH_NLOHMANN
// Extremely small JSON helper for Phase 5 fallback builds.
std::string escape_json(const std::string& s) {
  std::string out;
  out.reserve(s.size() + 8);
  for (char c : s) {
    switch (c) {
    case '\\': out += "\\\\"; break;
    case '"': out += "\\\""; break;
    case '\n': out += "\\n"; break;
    case '\r': out += "\\r"; break;
    case '\t': out += "\\t"; break;
    default: out.push_back(c); break;
    }
  }
  return out;
}

struct ParsedAction {
  std::string type;
  std::string payload;
  std::string filename;
  std::string mime_type;
  std::string bytes_base64;
  bool ok = false;
};

std::string extract_json_string_field_naive(const std::string& json_text, const std::string& field) {
  // Very naive: looks for "field":"value".
  const std::string needle = "\"" + field + "\"";
  const auto pos = json_text.find(needle);
  if (pos == std::string::npos) return {};
  const auto colon = json_text.find(':', pos + needle.size());
  if (colon == std::string::npos) return {};
  const auto first_quote = json_text.find('"', colon + 1);
  if (first_quote == std::string::npos) return {};
  const auto second_quote = json_text.find('"', first_quote + 1);
  if (second_quote == std::string::npos) return {};
  return json_text.substr(first_quote + 1, second_quote - first_quote - 1);
}

ParsedAction parse_action_fallback(const std::string& action_json) {
  ParsedAction a;
  a.type = extract_json_string_field_naive(action_json, "type");
  a.payload = extract_json_string_field_naive(action_json, "payload");
  a.filename = extract_json_string_field_naive(action_json, "filename");
  a.mime_type = extract_json_string_field_naive(action_json, "mime_type");
  a.bytes_base64 = extract_json_string_field_naive(action_json, "bytes_base64");
  a.ok = !a.type.empty();
  return a;
}
#endif

} // namespace

AppController::AppController() = default;
AppController::~AppController() = default;

void AppController::initialize(const std::string& storage_path) {
  StateCallback cb;
  std::string snapshot;
  {
    std::lock_guard<std::mutex> lock(mu_);
    storage_path_ = storage_path;
    initialized_ = true;
    last_error_ = {};
    last_action_ = {};

    messages_.push_back(Message{.id = random_id(),
                                .role = "system",
                                .text = "Converge initialized",
                                .timestamp = now_epoch_seconds()});

    rebuild_engine_if_needed_locked();
    last_state_json_ = build_state_snapshot_locked();
    cb = ui_notifier_;
    snapshot = last_state_json_;
  }

  // IMPORTANT: invoke callback outside lock to avoid re-entrancy deadlocks.
  if (cb && !snapshot.empty()) {
    cb(snapshot);
  }
}

void AppController::observe_state(StateCallback cb) {
  StateCallback to_call;
  std::string snapshot;
  {
    std::lock_guard<std::mutex> lock(mu_);
    ui_notifier_ = std::move(cb);
    to_call = ui_notifier_;
    snapshot = last_state_json_;
  }

  // Immediately push the latest snapshot if available.
  if (to_call && !snapshot.empty()) {
    to_call(snapshot);
  }
}

std::string AppController::last_state_json() const {
  std::lock_guard<std::mutex> lock(mu_);
  return last_state_json_;
}

void AppController::dispatch_action(const std::string& action_json) {
  StateCallback cb;
  std::string snapshot;

  {
    std::lock_guard<std::mutex> lock(mu_);

    // Basic size guard (defense-in-depth for UI mistakes).
    if (action_json.size() > 1024u * 1024u) {
      last_error_ = ErrorInfo{.code = "ACTION_TOO_LARGE", .message = "Action JSON exceeds 1MiB"};
      messages_.push_back(Message{.id = random_id(),
                                  .role = "system",
                                  .text = last_error_.message,
                                  .timestamp = now_epoch_seconds()});
      ++revision_;
      last_state_json_ = build_state_snapshot_locked();
      cb = ui_notifier_;
      snapshot = last_state_json_;
    } else {
      if (!initialized_) {
        // Allow dispatch before init, but mark it.
        messages_.push_back(Message{.id = random_id(),
                                    .role = "system",
                                    .text = "Warning: dispatch_action called before initialize()",
                                    .timestamp = now_epoch_seconds()});
        rebuild_engine_if_needed_locked();
      }

      rebuild_engine_if_needed_locked();

      // Parse action
      std::string type;
      std::string request_id;
      std::uint64_t client_ts = 0;

  #if CONVERGE_BRIDGE_WITH_NLOHMANN
      json action = json::parse(action_json, nullptr, false);
      if (action.is_discarded() || !action.is_object()) {
        last_error_ = ErrorInfo{.code = "INVALID_ACTION_JSON", .message = "Invalid action JSON"};
        messages_.push_back(Message{.id = random_id(),
                                    .role = "system",
                                    .text = last_error_.message,
                                    .timestamp = now_epoch_seconds()});
        last_action_ = {};
        ++revision_;
        last_state_json_ = build_state_snapshot_locked();
        cb = ui_notifier_;
        snapshot = last_state_json_;
      } else {
        type = action.value("type", "");
        request_id = action.value("request_id", "");
        client_ts = action.value("client_timestamp", static_cast<std::uint64_t>(0));
  #else
      const auto action = parse_action_fallback(action_json);
      if (!action.ok) {
        last_error_ = ErrorInfo{.code = "INVALID_ACTION_JSON", .message = "Invalid action JSON"};
        messages_.push_back(Message{.id = random_id(),
                                    .role = "system",
                                    .text = last_error_.message,
                                    .timestamp = now_epoch_seconds()});
        last_action_ = {};
        ++revision_;
        last_state_json_ = build_state_snapshot_locked();
        cb = ui_notifier_;
        snapshot = last_state_json_;
      } else {
        type = action.type;
        request_id = extract_json_string_field_naive(action_json, "request_id");
        client_ts = 0;
  #endif

        if (type.empty()) {
          last_error_ = ErrorInfo{.code = "MISSING_ACTION_TYPE", .message = "Action missing required field: type"};
          messages_.push_back(Message{.id = random_id(),
                                      .role = "system",
                                      .text = last_error_.message,
                                      .timestamp = now_epoch_seconds()});
          last_action_ = {};
          ++revision_;
          last_state_json_ = build_state_snapshot_locked();
          cb = ui_notifier_;
          snapshot = last_state_json_;
        } else {
          last_action_ = LastAction{.type = type, .request_id = request_id, .client_timestamp = client_ts};

          // Prepare context
          converge::graph::AgentContext ctx;
          ctx.session_id = "default";

          bool should_run = true;

          if (type == "USER_QUERY") {
            const std::string payload =
  #if CONVERGE_BRIDGE_WITH_NLOHMANN
                action.value("payload", "");
  #else
                action.payload;
  #endif
            ctx.user_query_raw = payload;

            messages_.push_back(Message{.id = random_id(),
                                        .role = "user",
                                        .text = payload,
                                        .timestamp = now_epoch_seconds()});
          } else if (type == "UPLOAD_DOCUMENT") {
            // Example:
            // {"type":"UPLOAD_DOCUMENT","filename":"a.pdf","mime_type":"application/pdf","bytes_base64":"..."}
            const std::string filename =
  #if CONVERGE_BRIDGE_WITH_NLOHMANN
                action.value("filename", "");
  #else
                action.filename;
  #endif

            const std::string mime =
  #if CONVERGE_BRIDGE_WITH_NLOHMANN
                action.value("mime_type", "");
  #else
                action.mime_type;
  #endif

            const std::string bytes_b64 =
  #if CONVERGE_BRIDGE_WITH_NLOHMANN
                action.value("bytes_base64", "");
  #else
                action.bytes_base64;
  #endif

            if (filename.empty() || bytes_b64.empty()) {
              last_error_ = ErrorInfo{.code = "UPLOAD_MISSING_FIELDS",
                                      .message = "UPLOAD_DOCUMENT missing filename or bytes_base64"};
              messages_.push_back(Message{.id = random_id(),
                                          .role = "system",
                                          .text = last_error_.message,
                                          .timestamp = now_epoch_seconds()});
              should_run = false;
            } else {
              auto decoded = converge::bridge::base64_decode(bytes_b64);
              if (!decoded.has_value()) {
                last_error_ = ErrorInfo{.code = "UPLOAD_INVALID_BASE64", .message = "UPLOAD_DOCUMENT invalid base64"};
                messages_.push_back(Message{.id = random_id(),
                                            .role = "system",
                                            .text = last_error_.message,
                                            .timestamp = now_epoch_seconds()});
                should_run = false;
              } else {
                ctx.user_query_raw = "upload document";
                ctx.put<std::string>("uploaded_filename", filename);
                if (!mime.empty()) {
                  ctx.put<std::string>("uploaded_mime_type", mime);
                }
                ctx.put<std::vector<std::uint8_t>>("uploaded_file_bytes", std::move(*decoded));

                messages_.push_back(Message{.id = random_id(),
                                            .role = "user",
                                            .text = "Uploaded: " + filename,
                                            .timestamp = now_epoch_seconds()});
              }
            }
          } else {
            last_error_ = ErrorInfo{.code = "UNKNOWN_ACTION_TYPE", .message = "Unknown action type: " + type};
            messages_.push_back(Message{.id = random_id(),
                                        .role = "system",
                                        .text = last_error_.message,
                                        .timestamp = now_epoch_seconds()});
            should_run = false;
          }

          if (should_run) {
            run_intent_and_update_locked(ctx);
          }

          ++revision_;
          last_state_json_ = build_state_snapshot_locked();
          cb = ui_notifier_;
          snapshot = last_state_json_;
        }
      }
    }
  }

  // IMPORTANT: invoke callback outside lock to avoid re-entrancy deadlocks.
  if (cb && !snapshot.empty()) {
    cb(snapshot);
  }
}

void AppController::rebuild_engine_if_needed_locked() {
  if (engine_) {
    return;
  }

  converge::graph::GraphEngine::Registry reg;

  // Core nodes
  reg[converge::graph::GraphEngine::kNodeEntryRouter] = converge::graph::make_node_entry_router();
  reg[converge::graph::GraphEngine::kNodeGlobalError] = converge::graph::make_node_global_error();
  reg["NODE_RECOVERY_STRATEGY"] = converge::graph::make_node_recovery_strategy();

  // Domain nodes
  reg["NODE_FINANCE_SYNC"] = converge::graph::make_node_finance_sync();
  reg["NODE_NEWS_FETCH"] = converge::graph::make_node_news_fetch();
  reg["NODE_SOCIAL_SYNC"] = converge::graph::make_node_social_sync();

  // Ingestion flow
  reg["NODE_INGEST_DOC"] = converge::graph::make_node_ingest_doc();
  reg["NODE_ANALYZE_TEXT"] = converge::graph::make_node_analyze_text();
  reg["NODE_REVIEW_EVENTS"] = converge::graph::make_node_review_events();

  engine_ = std::make_unique<converge::graph::GraphEngine>(std::move(reg), converge::graph::make_stub_router_model());
}

void AppController::run_intent_and_update_locked(converge::graph::AgentContext& ctx) {
  last_error_ = {};

  if (!engine_) {
    last_error_ = ErrorInfo{.code = "ENGINE_NOT_INITIALIZED", .message = "Engine not initialized"};
    messages_.push_back(Message{.id = random_id(),
                                .role = "assistant",
                                .text = "Error: Engine not initialized",
                                .timestamp = now_epoch_seconds()});
    return;
  }

  engine_->process_intent(ctx);

  // Pull useful outputs into our state store.
  if (ctx.has_error) {
    last_error_ = ErrorInfo{.code = "ENGINE_ERROR", .message = ctx.last_error_msg};
  }

  news_feed_json_ = safe_get_string(ctx, "news_feed_json");
  extracted_events_json_ = safe_get_string(ctx, "extracted_events_json");
  llm_inferred_events_json_ = safe_get_string(ctx, "llm_inferred_events_json");

  finance_status_ = safe_get_string(ctx, "finance_status");
  accounts_count_ = safe_get_int(ctx, "accounts_count");

  social_status_ = safe_get_string(ctx, "social_status");
  social_available_platforms_ = safe_get_string(ctx, "social_available_platforms");

  // Generate a simple assistant response.
  if (ctx.has_error) {
    messages_.push_back(Message{.id = random_id(),
                                .role = "assistant",
                                .text = "I hit an error: " + ctx.last_error_msg,
                                .timestamp = now_epoch_seconds()});
  } else {
    std::string summary = "Done.";

    if (!finance_status_.empty()) {
      summary = "Finance: " + finance_status_ + " (accounts: " + std::to_string(accounts_count_) + ")";
    }

    if (!social_status_.empty()) {
      summary = "Social: " + social_status_;
      if (!social_available_platforms_.empty()) {
        summary += " (available: " + social_available_platforms_ + ")";
      }
    }

    if (!news_feed_json_.empty()) {
      summary = "News updated.";
    }

    if (!extracted_events_json_.empty() || !llm_inferred_events_json_.empty()) {
      summary = "Calendar extraction ready for review.";
    }

    messages_.push_back(Message{.id = random_id(),
                                .role = "assistant",
                                .text = summary,
                                .timestamp = now_epoch_seconds()});
  }
}

std::string AppController::build_state_snapshot_locked() const {
#if CONVERGE_BRIDGE_WITH_NLOHMANN
  json j;

  j["schema_version"] = kSchemaVersion;
  j["revision"] = revision_;

  j["app"] = {
      {"name", "Converge"},
      {"phase", 5},
      {"storage_path", storage_path_},
  };

  j["error"] = {
      {"code", last_error_.code},
      {"message", last_error_.message},
  };

  j["last_action"] = {
      {"type", last_action_.type},
      {"request_id", last_action_.request_id},
      {"client_timestamp", last_action_.client_timestamp},
  };

  json msgs = json::array();
  for (const auto& m : messages_) {
    msgs.push_back({
        {"id", m.id},
        {"role", m.role},
        {"text", m.text},
        {"timestamp", m.timestamp},
    });
  }
  j["messages"] = std::move(msgs);

  j["domains"] = {
      {"finance", {
                      {"status", finance_status_},
                      {"accounts_count", accounts_count_},
                  }},
      {"social", {
                     {"status", social_status_},
                     {"available_platforms_csv", social_available_platforms_},
                 }},
      // These are JSON strings already (produced by Phase 3/4 modules). Keep as strings
      // so native can parse/forward incrementally.
      {"news", {
                   {"feed_json", news_feed_json_},
               }},
      {"calendar", {
                      {"extracted_events_json", extracted_events_json_},
                      {"llm_inferred_events_json", llm_inferred_events_json_},
                  }},
  };

  return j.dump();
#else
  std::ostringstream oss;
  oss << "{";
  oss << "\"schema_version\":" << kSchemaVersion << ",";
  oss << "\"revision\":" << revision_ << ",";
  oss << "\"app\":{";
  oss << "\"name\":\"Converge\",";
  oss << "\"phase\":5,";
  oss << "\"storage_path\":\"" << escape_json(storage_path_) << "\"";
  oss << "},";
  oss << "\"error\":{";
  oss << "\"code\":\"" << escape_json(last_error_.code) << "\",";
  oss << "\"message\":\"" << escape_json(last_error_.message) << "\"";
  oss << "},";
  oss << "\"last_action\":{";
  oss << "\"type\":\"" << escape_json(last_action_.type) << "\",";
  oss << "\"request_id\":\"" << escape_json(last_action_.request_id) << "\",";
  oss << "\"client_timestamp\":" << last_action_.client_timestamp;
  oss << "},";
  oss << "\"messages\":[";
  for (std::size_t i = 0; i < messages_.size(); ++i) {
    const auto& m = messages_[i];
    if (i) oss << ",";
    oss << "{";
    oss << "\"id\":\"" << escape_json(m.id) << "\",";
    oss << "\"role\":\"" << escape_json(m.role) << "\",";
    oss << "\"text\":\"" << escape_json(m.text) << "\",";
    oss << "\"timestamp\":" << m.timestamp;
    oss << "}";
  }
  oss << "],";
  oss << "\"domains\":{";
  oss << "\"finance\":{";
  oss << "\"status\":\"" << escape_json(finance_status_) << "\",";
  oss << "\"accounts_count\":" << accounts_count_;
  oss << "},";
  oss << "\"social\":{";
  oss << "\"status\":\"" << escape_json(social_status_) << "\",";
  oss << "\"available_platforms_csv\":\"" << escape_json(social_available_platforms_) << "\"";
  oss << "},";
  oss << "\"news\":{";
  oss << "\"feed_json\":\"" << escape_json(news_feed_json_) << "\"";
  oss << "},";
  oss << "\"calendar\":{";
  oss << "\"extracted_events_json\":\"" << escape_json(extracted_events_json_) << "\",";
  oss << "\"llm_inferred_events_json\":\"" << escape_json(llm_inferred_events_json_) << "\"";
  oss << "}";
  oss << "}";
  oss << "}";
  return oss.str();
#endif
}

} // namespace converge::bridge
