#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#if CONVERGE_USE_MODULES
import converge.common.result;
import converge.finance.financial_manager;
import converge.finance.http;
import converge.finance.token_store;
import converge.security.ivault;
#else
#include "converge/finance/financial_manager.hpp"
#include "converge/security/ivault.hpp"
#endif

namespace converge::finance {

namespace {

class MockVault final : public converge::security::IVault {
public:
  std::string last_plaintext;

  std::vector<std::uint8_t> encrypt(const std::string& plaintext) override {
    last_plaintext = plaintext;
    // Fake "encryption": reverse bytes and add marker.
    std::vector<std::uint8_t> out;
    out.reserve(plaintext.size() + 1);
    out.push_back(0xA5);
    for (auto it = plaintext.rbegin(); it != plaintext.rend(); ++it) {
      out.push_back(static_cast<std::uint8_t>(*it));
    }
    return out;
  }

  std::optional<std::string> decrypt(const std::vector<std::uint8_t>& cipher_data) override {
    if (cipher_data.empty() || cipher_data[0] != 0xA5) {
      return std::nullopt;
    }
    std::string out;
    out.reserve(cipher_data.size() - 1);
    for (std::size_t i = cipher_data.size(); i-- > 1;) {
      out.push_back(static_cast<char>(cipher_data[i]));
    }
    return out;
  }
};

class MockHttpClient final : public IHttpClient {
public:
  HttpRequest last_req;
  HttpResponse response{200, "{\"access_token\":\"access-sandbox-123\"}"};

  converge::common::Result<HttpResponse> post(const HttpRequest& req) override {
    last_req = req;
    return converge::common::Result<HttpResponse>::success(response);
  }
};

class InMemoryTokenStore final : public ITokenStore {
public:
  std::vector<std::vector<std::uint8_t>> tokens;

  converge::common::Result<void> add_encrypted_token(std::vector<std::uint8_t> encrypted_token) override {
    tokens.push_back(std::move(encrypted_token));
    return converge::common::Result<void>::success();
  }

  converge::common::Result<std::vector<std::vector<std::uint8_t>>> list_encrypted_tokens() const override {
    return converge::common::Result<std::vector<std::vector<std::uint8_t>>>::success(tokens);
  }
};

} // namespace

TEST(FinancialManager, LinkNewAccountEncryptsImmediatelyAndPersistsEncryptedBlob) {
  auto vault = std::make_shared<MockVault>();
  auto http = std::make_shared<MockHttpClient>();
  auto store = std::make_shared<InMemoryTokenStore>();

  FinancialManager::Config cfg;
  cfg.plaid_client_id = "id";
  cfg.plaid_secret = "secret";
  cfg.plaid_base_url = "https://production.plaid.com";

  FinancialManager mgr(vault, http, store, cfg);

  auto r = mgr.link_new_account("public-token-xyz");
  EXPECT_TRUE(r.ok) << r.error;

  EXPECT_EQ(vault->last_plaintext, "access-sandbox-123");
  ASSERT_EQ(store->tokens.size(), 1u);
  EXPECT_FALSE(store->tokens[0].empty());
  EXPECT_EQ(store->tokens[0][0], 0xA5);
}

TEST(FinancialManager, GetAllAccountsSkipsTokensThatFailDecrypt) {
  auto vault = std::make_shared<MockVault>();
  auto http = std::make_shared<MockHttpClient>();
  auto store = std::make_shared<InMemoryTokenStore>();

  FinancialManager::Config cfg;
  cfg.plaid_client_id = "id";
  cfg.plaid_secret = "secret";

  FinancialManager mgr(vault, http, store, cfg);

  // Add an invalid blob (won't decrypt).
  store->tokens.push_back({0x00, 0x01});

  auto r = mgr.get_all_accounts();
  EXPECT_TRUE(r.ok) << r.error;
  EXPECT_TRUE(r.value.empty());
}

} // namespace converge::finance
