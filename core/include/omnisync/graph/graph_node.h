#pragma once

#include "omnisync/types.h"

#include <memory>
#include <string>

namespace omnisync::graph {

class GraphNode {
public:
  virtual ~GraphNode() = default;

  // Strict contract: nodes mutate Context and must not depend on each other by linking.
  // Each node lives in its own translation unit.
  virtual void execute(omnisync::Context& ctx) = 0;

  // Human-readable identifier for routing / debugging.
  virtual std::string name() const = 0;
};

using GraphNodePtr = std::unique_ptr<GraphNode>;

} // namespace omnisync::graph
