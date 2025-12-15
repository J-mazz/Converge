module;

#include <memory>

export module converge.nodes.domain_nodes;

import converge.graph.inode;

export namespace converge::graph {

std::shared_ptr<INode> make_node_finance_sync();
std::shared_ptr<INode> make_node_news_fetch();
std::shared_ptr<INode> make_node_social_sync();

} // namespace converge::graph
