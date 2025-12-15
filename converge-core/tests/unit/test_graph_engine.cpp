#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <unordered_map>

#if CONVERGE_USE_MODULES
import converge.graph.context;
import converge.graph.graph_engine;
import converge.graph.imodel;
import converge.graph.inode;
import converge.graph.model_factory;
#else
#include "converge/graph/graph_engine.hpp"
#include "converge/graph/model_factory.hpp"
#endif

namespace converge::graph {

namespace {

class CountingNode final : public INode {
public:
  explicit CountingNode(std::string id, int* counter, bool succeed = true, bool complete = false)
      : id_(std::move(id)), counter_(counter), succeed_(succeed), complete_(complete) {}

  std::string id() const override { return id_; }

  bool execute(AgentContext& ctx) override {
    if (counter_) {
      (*counter_)++;
    }
    if (complete_) {
      ctx.is_complete = true;
    }
    return succeed_;
  }

private:
  std::string id_;
  int* counter_;
  bool succeed_;
  bool complete_;
};

class ScriptedModel final : public IModel {
public:
  std::string predict_next(const AgentContext& /*ctx*/, const std::string& last_node_id, bool last_success) override {
    if (!last_success) {
      return "NODE_RECOVERY_STRATEGY";
    }
    if (last_node_id == "NODE_ENTRY_ROUTER") {
      return "NODE_A";
    }
    if (last_node_id == "NODE_A") {
      return "NODE_B";
    }
    return "NODE_GLOBAL_ERROR";
  }
};

} // namespace

TEST(GraphEngine, RunsNodesAndRoutesAfterEachExecution) {
  int entry_count = 0;
  int a_count = 0;
  int b_count = 0;

  GraphEngine::Registry reg;
  reg.emplace("NODE_ENTRY_ROUTER", std::make_shared<CountingNode>("NODE_ENTRY_ROUTER", &entry_count, true, false));
  reg.emplace("NODE_A", std::make_shared<CountingNode>("NODE_A", &a_count, true, false));
  reg.emplace("NODE_B", std::make_shared<CountingNode>("NODE_B", &b_count, true, true)); // completes
  reg.emplace("NODE_GLOBAL_ERROR", std::make_shared<CountingNode>("NODE_GLOBAL_ERROR", nullptr, false, true));
  reg.emplace("NODE_RECOVERY_STRATEGY", std::make_shared<CountingNode>("NODE_RECOVERY_STRATEGY", nullptr, false, true));

  auto model = std::make_shared<ScriptedModel>();
  GraphEngine engine(reg, model);

  AgentContext ctx;
  ctx.user_query_raw = "hello";

  engine.process_intent(ctx);

  EXPECT_TRUE(ctx.is_complete);
  EXPECT_FALSE(ctx.has_error);
  EXPECT_EQ(entry_count, 1);
  EXPECT_EQ(a_count, 1);
  EXPECT_EQ(b_count, 1);
}

TEST(GraphEngine, MissingNodeFallsBackToGlobalError) {
  GraphEngine::Registry reg;
  reg.emplace("NODE_GLOBAL_ERROR", std::make_shared<CountingNode>("NODE_GLOBAL_ERROR", nullptr, false, true));

  auto model = make_stub_router_model();
  GraphEngine engine(reg, model);

  AgentContext ctx;
  ctx.user_query_raw = "balance";

  engine.process_intent(ctx);

  EXPECT_TRUE(ctx.is_complete);
  EXPECT_TRUE(ctx.has_error);
  EXPECT_NE(ctx.last_error_msg.find("Node not found"), std::string::npos);
}

} // namespace converge::graph
