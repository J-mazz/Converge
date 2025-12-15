#if CONVERGE_USE_MODULES
module;

#include <memory>
#include <string>
#include <vector>

module converge.nodes.domain_nodes;

import converge.graph.context;
import converge.graph.inode;
import converge.social.social_manager;
#else
#include "converge/graph/inode.hpp"

#include "converge/social/social_manager.hpp"

#include "converge/nodes/domain_nodes.hpp"

#include <memory>
#include <string>
#include <vector>
#endif

namespace converge::graph {

namespace {

class NodeSocialSync final : public INode {
public:
  std::string id() const override { return "NODE_SOCIAL_SYNC"; }

  bool execute(AgentContext& ctx) override {
    // Shell module behavior:
    // - Native UI handles OAuth and calls into core to register accounts.
    // - Core provides platform availability for dropdown rendering.
    converge::social::SocialManager mgr;

    const auto available = mgr.get_available_platforms();
    std::string csv;
    for (std::size_t i = 0; i < available.size(); ++i) {
      if (i != 0) csv += ",";
      csv += converge::social::SocialManager::platform_to_string(available[i]);
    }

    ctx.put<std::string>("social_status", "ok");
    ctx.put<std::string>("social_available_platforms", csv);

    // Keep a dummy embedding for scaffolding compatibility.
    ctx.put<std::vector<float>>("social_dummy_embedding", std::vector<float>{0.1f, 0.2f, 0.3f});
    return true;
  }
};

} // namespace

std::shared_ptr<INode> make_node_social_sync() {
  return std::make_shared<NodeSocialSync>();
}

} // namespace converge::graph
