#pragma once

#include "omnisync/finance/token_sink.h"
#include "omnisync/types.h"

#include <string>
#include <vector>

namespace omnisync::finance {

class PlaidClient {
public:
  explicit PlaidClient(TokenSink& token_sink);

  // Exchanges a Plaid public_token for an access token.
  // The access token is immediately passed to TokenSink; it is not stored.
  void exchange_public_token(const std::string& public_token);

  // Retrieves account balances for UI rendering.
  // This scaffold returns mock data.
  std::vector<omnisync::Account> fetch_balances() const;

private:
  TokenSink& token_sink_;
};

} // namespace omnisync::finance
