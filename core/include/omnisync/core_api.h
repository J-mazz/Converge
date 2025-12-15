#pragma once

#include "omnisync/graph/dag_engine.h"
#include "omnisync/social/social_manager.h"
#include "omnisync/types.h"

namespace omnisync {

// Thin facade for platform layers.
class CoreApi {
public:
  std::string handle_query(const std::string& user_query);

  // Social shell state.
  omnisync::social::SocialManager& social();

private:
  omnisync::graph::DagEngine dag_;
  omnisync::social::SocialManager social_;
};

} // namespace omnisync
