#pragma once

#if CONVERGE_USE_MODULES
import converge.nodes.domain_nodes;
#else

#include "converge/graph/inode.hpp"

#include <memory>

namespace converge::graph {

std::shared_ptr<INode> make_node_finance_sync();
std::shared_ptr<INode> make_node_news_fetch();
std::shared_ptr<INode> make_node_social_sync();

} // namespace converge::graph

#endif
