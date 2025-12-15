module;

#include <memory>
#include <string>
#include <vector>

export module converge.finance.financial_manager;

import converge.common.result;
import converge.finance.http;
import converge.finance.models;
import converge.finance.token_store;
import converge.security.ivault;

export namespace converge::finance {

class FinancialManager {
public:
  struct Config {
    std::string plaid_client_id;
    std::string plaid_secret;
    std::string plaid_base_url = "https://production.plaid.com";
  };

  FinancialManager(std::shared_ptr<converge::security::IVault> vault,
                   std::shared_ptr<IHttpClient> http,
                   std::shared_ptr<ITokenStore> token_store,
                   Config cfg);

  // Called after Native UI finishes Plaid Link.
  // SECURITY: access tokens are encrypted immediately via IVault.
  converge::common::Result<void> link_new_account(const std::string& public_token);

  // Decrypt tokens, loop through them, fetch balances via API.
  // Scaffold returns empty accounts but validates the secure decrypt loop.
  converge::common::Result<std::vector<Account>> get_all_accounts();

private:
  std::shared_ptr<converge::security::IVault> vault_;
  std::shared_ptr<IHttpClient> http_;
  std::shared_ptr<ITokenStore> token_store_;
  Config cfg_;
};

} // namespace converge::finance
