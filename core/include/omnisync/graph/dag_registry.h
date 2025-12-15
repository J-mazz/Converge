#pragma once

#include "omnisync/graph/graph_node.h"

#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>

namespace omnisync::graph {

class DagRegistry {
public:
  using Factory = std::function<GraphNodePtr()>;

  static DagRegistry& instance();

  // Registers a factory for a specific intent key.
  // Returns false if the key already exists.
  bool register_factory(std::string intent_key, Factory factory);

  // Creates a node instance for an intent key, or nullptr if missing.
  GraphNodePtr create(const std::string& intent_key) const;

private:
  DagRegistry() = default;

  mutable std::mutex mu_;
  std::unordered_map<std::string, Factory> factories_;
};

// Helper to enforce node self-registration in its own translation unit.
#define OMNISYNC_REGISTER_NODE(INTENT_KEY, NODE_TYPE)                                  \
  namespace {                                                                          \
  const bool _omnisync_registered_##NODE_TYPE = []() {                                 \
    return ::omnisync::graph::DagRegistry::instance().register_factory(                \
        (INTENT_KEY), []() -> ::omnisync::graph::GraphNodePtr {                       \
          return std::make_unique<NODE_TYPE>();                                        \
        });                                                                            \
  }();                                                                                 \
  }

} // namespace omnisync::graph
