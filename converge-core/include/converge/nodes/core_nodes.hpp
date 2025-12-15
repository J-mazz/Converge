#pragma once

#if CONVERGE_USE_MODULES
import converge.nodes.core_nodes;
#else

#include "converge/graph/inode.hpp"

#include <memory>

namespace converge::graph {

std::shared_ptr<INode> make_node_entry_router();
std::shared_ptr<INode> make_node_global_error();
std::shared_ptr<INode> make_node_recovery_strategy();

} // namespace converge::graph

#endif
