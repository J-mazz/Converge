#include <gtest/gtest.h>

#include <string>

#if CONVERGE_USE_MODULES
import converge.graph.context;
#else
#include "converge/graph/context.hpp"
#endif

namespace converge::graph {

TEST(AgentContext, PutAndGetTypedValue) {
  AgentContext ctx;
  ctx.put<double>("plaid_balance", 123.45);

  auto v = ctx.get<double>("plaid_balance");
  ASSERT_TRUE(v.has_value());
  EXPECT_DOUBLE_EQ(*v, 123.45);
}

TEST(AgentContext, GetReturnsNulloptOnTypeMismatch) {
  AgentContext ctx;
  ctx.put<std::string>("x", "hello");

  auto v = ctx.get<int>("x");
  EXPECT_FALSE(v.has_value());
}

} // namespace converge::graph
