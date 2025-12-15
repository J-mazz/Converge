#pragma once

#if CONVERGE_USE_MODULES
import converge.nodes.ingestion_nodes;
#else

#include "converge/graph/inode.hpp"

#include <memory>

namespace converge::graph {

// Phase 4: ingestion flow node factories.
// These keep concrete node classes out of public headers while still allowing tests/apps
// to register nodes with the GraphEngine.
std::shared_ptr<INode> make_node_ingest_doc();
std::shared_ptr<INode> make_node_analyze_text();
std::shared_ptr<INode> make_node_review_events();

} // namespace converge::graph

#endif
