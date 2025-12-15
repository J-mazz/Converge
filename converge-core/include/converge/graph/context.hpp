#pragma once

// Transitional header: prefer modules when enabled.
#if CONVERGE_USE_MODULES
import converge.graph.context;
#else

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace converge::graph {

using EntityValue =
  std::variant<int, double, std::string, bool, std::vector<float>, std::vector<std::uint8_t>>;

struct AgentContext {
  std::string session_id;
  std::string user_query_raw;
  std::vector<float> query_embedding;

  std::unordered_map<std::string, EntityValue> memory;

  bool is_complete = false;
  bool has_error = false;
  std::string last_error_msg;

  std::string last_node_id;
  int hop_count = 0;

  template <typename T>
  void put(const std::string& key, T value) {
    memory[key] = EntityValue{std::move(value)};
  }

  template <typename T>
  std::optional<T> get(const std::string& key) const {
    if (auto it = memory.find(key); it != memory.end()) {
      if (std::holds_alternative<T>(it->second)) {
        return std::get<T>(it->second);
      }
    }
    return std::nullopt;
  }
};

} // namespace converge::graph

#endif
