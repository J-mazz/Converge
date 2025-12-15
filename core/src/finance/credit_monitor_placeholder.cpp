#include "omnisync/finance/credit_monitor.h"

namespace omnisync::finance {

omnisync::CreditScore CreditMonitor::get_credit_score_placeholder() const {
  omnisync::CreditScore s;
  s.score = 721;
  s.bureau = "Placeholder";
  s.as_of_iso8601 = "2025-12-15T00:00:00Z";
  return s;
}

} // namespace omnisync::finance
