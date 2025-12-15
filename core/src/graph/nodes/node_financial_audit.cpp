#include "omnisync/graph/dag_registry.h"

#include "omnisync/finance/credit_monitor.h"

#include <string>

namespace omnisync::graph {

class FinancialAuditNode final : public GraphNode {
public:
  std::string name() const override { return "FinancialAuditNode"; }

  void execute(omnisync::Context& ctx) override {
    // In a real build, balances come from PlaidClient (token stored by platform layer).
    // Here we just return placeholder credit info.
    finance::CreditMonitor monitor;
    ctx.credit_score = monitor.get_credit_score_placeholder();

    ctx.response_text = "Finance audit (scaffold): credit score placeholder available; balances are mocked.";
  }
};

OMNISYNC_REGISTER_NODE("financial_audit", FinancialAuditNode)

} // namespace omnisync::graph
