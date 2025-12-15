#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#if CONVERGE_USE_MODULES
import converge.graph.context;
import converge.graph.graph_engine;
import converge.graph.imodel;
import converge.graph.inode;
import converge.graph.model_factory;
import converge.nodes.ingestion_nodes;
#else
#include "converge/graph/graph_engine.hpp"
#include "converge/graph/model_factory.hpp"
#include "converge/nodes/ingestion_nodes.hpp"
#endif

namespace converge::graph {

namespace {

class EntryRouterNode final : public INode {
public:
  std::string id() const override { return "NODE_ENTRY_ROUTER"; }
  bool execute(AgentContext& /*ctx*/) override { return true; }
};

class GlobalErrorNode final : public INode {
public:
  std::string id() const override { return "NODE_GLOBAL_ERROR"; }
  bool execute(AgentContext& ctx) override {
    ctx.has_error = true;
    if (ctx.last_error_msg.empty()) {
      ctx.last_error_msg = "global error";
    }
    ctx.is_complete = true;
    return false;
  }
};

class RecoveryNode final : public INode {
public:
  std::string id() const override { return "NODE_RECOVERY_STRATEGY"; }
  bool execute(AgentContext& ctx) override {
    // In real system this would attempt retries or partial fallbacks.
    ctx.put<std::string>("recovery", "invoked");
    return true;
  }
};

} // namespace

TEST(IngestionGraphFlow, EntryToIngestAnalyzeReviewCompletes) {
  GraphEngine::Registry reg;
  reg["NODE_ENTRY_ROUTER"] = std::make_shared<EntryRouterNode>();
  reg["NODE_GLOBAL_ERROR"] = std::make_shared<GlobalErrorNode>();
  reg["NODE_RECOVERY_STRATEGY"] = std::make_shared<RecoveryNode>();

  reg["NODE_INGEST_DOC"] = make_node_ingest_doc();
  reg["NODE_ANALYZE_TEXT"] = make_node_analyze_text();
  reg["NODE_REVIEW_EVENTS"] = make_node_review_events();

  GraphEngine engine(reg, make_stub_router_model());

  AgentContext ctx;
  ctx.user_query_raw = "upload this document";

  const std::string filename = "sample.txt";
  const std::string content = "Syllabus\nDue: 2025-12-31\nMeet next tuesday in class\n";

  ctx.put<std::string>("uploaded_filename", filename);
  ctx.put<std::vector<std::uint8_t>>("uploaded_file_bytes",
                                     std::vector<std::uint8_t>(content.begin(), content.end()));

  engine.process_intent(ctx);

  EXPECT_TRUE(ctx.is_complete);
  EXPECT_FALSE(ctx.has_error);

  auto count = ctx.get<int>("extracted_events_count");
  ASSERT_TRUE(count.has_value());
  EXPECT_GE(*count, 1);

  auto json = ctx.get<std::string>("extracted_events_json");
  ASSERT_TRUE(json.has_value());
  EXPECT_NE(json->find("Extracted Deadline"), std::string::npos);

  auto review_ready = ctx.get<bool>("review_ready");
  ASSERT_TRUE(review_ready.has_value());
  EXPECT_TRUE(*review_ready);
}

} // namespace converge::graph
