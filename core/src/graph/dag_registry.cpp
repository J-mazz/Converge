#include "omnisync/graph/dag_registry.h"

namespace omnisync::graph {

DagRegistry& DagRegistry::instance() {
  static DagRegistry inst;
  return inst;
}

bool DagRegistry::register_factory(std::string intent_key, Factory factory) {
  std::scoped_lock lk(mu_);
  auto [it, inserted] = factories_.emplace(std::move(intent_key), std::move(factory));
  return inserted;
}

GraphNodePtr DagRegistry::create(const std::string& intent_key) const {
  std::scoped_lock lk(mu_);
  auto it = factories_.find(intent_key);
  if (it == factories_.end()) {
    return nullptr;
  }
  return (it->second)();
}

} // namespace omnisync::graph
