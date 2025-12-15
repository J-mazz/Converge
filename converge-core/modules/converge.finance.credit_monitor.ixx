module;

#include <memory>

export module converge.finance.credit_monitor;

import converge.finance.models;

export namespace converge::finance {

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
