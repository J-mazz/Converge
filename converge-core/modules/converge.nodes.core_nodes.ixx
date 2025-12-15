module;

#include <memory>

export module converge.nodes.core_nodes;

import converge.graph.inode;

export namespace converge::graph {

std::shared_ptr<INode> make_node_entry_router();
std::shared_ptr<INode> make_node_global_error();
std::shared_ptr<INode> make_node_recovery_strategy();

} // namespace converge::graph
