#include "omnisync/finance/plaid_client.h"

#include <chrono>
#include <sstream>

namespace omnisync::finance {

PlaidClient::PlaidClient(TokenSink& token_sink) : token_sink_(token_sink) {}

void PlaidClient::exchange_public_token(const std::string& public_token) {
  // SECURITY: never persist tokens in core.
  // This scaffold generates a fake access token and immediately hands it off.
  const auto now = std::chrono::system_clock::now().time_since_epoch();
  const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now).count();

  std::ostringstream oss;
  oss << "access-sandbox-" << ms << "-" << public_token;
  token_sink_.store_plaid_access_token(oss.str());
}

std::vector<omnisync::Account> PlaidClient::fetch_balances() const {
  return {
      {.institution = "Demo Bank", .name = "Checking", .balance = 1532.11, .currency = "USD"},
      {.institution = "Demo Bank", .name = "Savings", .balance = 8400.00, .currency = "USD"},
  };
}

} // namespace omnisync::finance
