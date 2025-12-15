#pragma once

#if CONVERGE_USE_MODULES
import converge.finance.models;
#else

#include <string>
#include <vector>

namespace converge::finance {

struct Transaction {
  std::string id;
  double amount = 0.0;
  std::string merchant;
  std::string date;
  std::string category; // e.g., "Food", "Travel"
};

struct Account {
  std::string account_id;
  std::string institution_name; // e.g., "Chase", "Wells Fargo"
  std::string type;             // "checking", "savings", "credit"
  double current_balance = 0.0;
  std::vector<Transaction> recent_transactions;
};

struct CreditScore {
  int score = 0;
  std::string source; // "Equifax", "TransUnion"
  std::string date_fetched;
};

} // namespace converge::finance

#endif
