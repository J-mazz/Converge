#pragma once

#include "omnisync/types.h"

namespace omnisync::finance {

class CreditMonitor {
public:
  // Stubbed interface for future bureau integration.
  omnisync::CreditScore get_credit_score_placeholder() const;
};

} // namespace omnisync::finance
