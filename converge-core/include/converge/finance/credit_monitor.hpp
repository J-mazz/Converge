#pragma once

#if CONVERGE_USE_MODULES
import converge.finance.credit_monitor;
#else

#include "converge/finance/models.hpp"

#include <memory>

namespace converge::finance {

class ICreditMonitor {
public:
  virtual ~ICreditMonitor() = default;
  virtual CreditScore fetch_score() = 0;
};

// Placeholder for Phase 2
class MockCreditMonitor final : public ICreditMonitor {
public:
  CreditScore fetch_score() override {
    return {
        785,
        "Simulated_TransUnion",
        "2025-10-27",
    };
  }
};

} // namespace converge::finance

#endif
