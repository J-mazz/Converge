#include "omnisync/graph/dag_registry.h"

#include <string>

namespace omnisync::graph {

class SocialSyncNode final : public GraphNode {
public:
  std::string name() const override { return "SocialSyncNode"; }

  void execute(omnisync::Context& ctx) override {
    // Shell module: OAuth flows live in native UI. Core only tracks active services.
    ctx.response_text =
        "Social sync is a shell in this scaffold. Use the native UI to complete OAuth, "
        "then pass tokens/active-services to core.";
  }
};

OMNISYNC_REGISTER_NODE("social_sync", SocialSyncNode)

} // namespace omnisync::graph
