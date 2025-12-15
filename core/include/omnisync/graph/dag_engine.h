#pragma once

#include "omnisync/types.h"

#include <string>

namespace omnisync::graph {

class DagEngine {
public:
  // Dispatches the request through the heuristic classifier and executes the chosen node.
  void run(omnisync::Context& ctx);

  // Convenience helper for simple callers.
  std::string run_text(const std::string& user_query);
};

} // namespace omnisync::graph
