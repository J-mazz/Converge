#if CONVERGE_USE_MODULES
module;

#include <memory>
#include <string>
#include <utility>
#include <vector>

module converge.finance.financial_manager;

import converge.security.secure_wipe;
import converge.common.result;
#else
#include "converge/finance/financial_manager.hpp"

#include "converge/security/secure_wipe.hpp"

#include <string>
#endif

namespace converge::finance {

namespace {

// Extremely small JSON extraction (scaffold).
// We avoid a full JSON dependency here; tests use controlled responses.
converge::common::Result<std::string> extract_json_string_field(const std::string& json, const std::string& field) {
  // Looks for: "field" : "value"
  const std::string needle = "\"" + field + "\"";
  auto pos = json.find(needle);
  if (pos == std::string::npos) {
    return converge::common::Result<std::string>::failure("missing field: " + field);
  }
  pos = json.find(':', pos);
  if (pos == std::string::npos) {
    return converge::common::Result<std::string>::failure("malformed json near field: " + field);
  }
  pos = json.find('"', pos);
  if (pos == std::string::npos) {
    return converge::common::Result<std::string>::failure("malformed json string for field: " + field);
  }
  auto end = json.find('"', pos + 1);
  if (end == std::string::npos) {
    return converge::common::Result<std::string>::failure("unterminated json string for field: " + field);
  }
  return converge::common::Result<std::string>::success(json.substr(pos + 1, end - (pos + 1)));
}

} // namespace

FinancialManager::FinancialManager(std::shared_ptr<converge::security::IVault> vault,
                                   std::shared_ptr<IHttpClient> http,
                                   std::shared_ptr<ITokenStore> token_store,
                                   Config cfg)
    : vault_(std::move(vault)), http_(std::move(http)), token_store_(std::move(token_store)), cfg_(std::move(cfg)) {}

converge::common::Result<void> FinancialManager::link_new_account(const std::string& public_token) {
  if (!vault_) {
    return converge::common::Result<void>::failure("vault not configured");
  }
  if (!http_) {
    return converge::common::Result<void>::failure("http client not configured");
  }
  if (!token_store_) {
    return converge::common::Result<void>::failure("token store not configured");
  }
  if (cfg_.plaid_client_id.empty() || cfg_.plaid_secret.empty()) {
    return converge::common::Result<void>::failure("plaid credentials not configured");
  }

  // 1) Exchange token (network request).
  HttpRequest req;
  req.url = cfg_.plaid_base_url + "/item/public_token/exchange";
  req.headers.emplace("Content-Type", "application/json");

  // Minimal JSON body builder.
  req.body = std::string{"{"}
      + "\"client_id\":\"" + cfg_.plaid_client_id + "\","
      + "\"secret\":\"" + cfg_.plaid_secret + "\","
      + "\"public_token\":\"" + public_token + "\"" + "}";

  auto resp_r = http_->post(req);
  if (!resp_r.ok) {
    return converge::common::Result<void>::failure("plaid exchange request failed: " + resp_r.error);
  }
  if (resp_r.value.status_code != 200) {
    return converge::common::Result<void>::failure("plaid exchange http " + std::to_string(resp_r.value.status_code));
  }

  auto token_r = extract_json_string_field(resp_r.value.text, "access_token");
  if (!token_r.ok) {
    return converge::common::Result<void>::failure("plaid response parse failed: " + token_r.error);
  }

  std::string access_token = std::move(token_r.value);

  // 2) Encrypt immediately via Vault.
  auto encrypted = vault_->encrypt(access_token);

  // 3) Persist encrypted_token to disk.
  auto store_r = token_store_->add_encrypted_token(encrypted);

  // 4) Data sanitization: clear sensitive strings from memory.
  converge::security::secure_wipe(access_token);

  if (!store_r.ok) {
    return converge::common::Result<void>::failure("failed to persist encrypted token: " + store_r.error);
  }

  return converge::common::Result<void>::success();
}

converge::common::Result<std::vector<Account>> FinancialManager::get_all_accounts() {
  if (!vault_ || !http_ || !token_store_) {
    return converge::common::Result<std::vector<Account>>::failure("financial manager not configured");
  }

  // Load encrypted tokens.
  auto tokens_r = token_store_->list_encrypted_tokens();
  if (!tokens_r.ok) {
    return converge::common::Result<std::vector<Account>>::failure(tokens_r.error);
  }

  // Secure loop: decrypt each token and (eventually) fetch balances.
  // Scaffold: we validate the decrypt and sanitization behavior, but do not hit live APIs.
  for (const auto& enc : tokens_r.value) {
    auto token_opt = vault_->decrypt(enc);
    if (!token_opt.has_value()) {
      // Authentication required or invalid cipher.
      continue;
    }

    std::string token = std::move(*token_opt);

    // TODO(Phase 2+): call /accounts/balance/get, /transactions/get, aggregate.
    // All HTTP should go through IHttpClient (cpr-backed implementation).

    converge::security::secure_wipe(token);
  }

  return converge::common::Result<std::vector<Account>>::success({});
}

} // namespace converge::finance
