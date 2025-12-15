#include <gtest/gtest.h>

#if CONVERGE_USE_MODULES
import converge.finance.credit_monitor;
#else
#include "converge/finance/credit_monitor.hpp"
#endif

namespace converge::finance {

TEST(MockCreditMonitor, ReturnsRobustMockData) {
  MockCreditMonitor m;
  auto s = m.fetch_score();

  EXPECT_GE(s.score, 300);
  EXPECT_LE(s.score, 850);
  EXPECT_FALSE(s.source.empty());
  EXPECT_FALSE(s.date_fetched.empty());
}

} // namespace converge::finance
