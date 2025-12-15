#if CONVERGE_USE_MODULES
module;

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

module converge.nodes.domain_nodes;

import converge.graph.context;
import converge.graph.inode;
import converge.common.result;
import converge.finance.financial_manager;
import converge.finance.http_factory;
import converge.finance.token_store;
import converge.security.ivault;
#else
#include "converge/graph/inode.hpp"

#include "converge/nodes/domain_nodes.hpp"

#include "converge/finance/financial_manager.hpp"
#include "converge/finance/http_factory.hpp"

#include "converge/security/ivault.hpp"

#include "converge/common/result.hpp"

#include "converge/finance/token_store.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>
#endif

namespace converge::graph {

namespace {

class StubVault final : public converge::security::IVault {
public:
  std::vector<std::uint8_t> encrypt(const std::string& /*plaintext*/) override {
    // Production: native layer supplies a hardware-backed implementation.
    return {0xA5};
  }

  std::optional<std::string> decrypt(const std::vector<std::uint8_t>& /*cipher_data*/) override {
    // Production: native layer may require biometric auth and return nullopt.
    return std::nullopt;
  }
};

class InMemoryTokenStore final : public converge::finance::ITokenStore {
public:
  converge::common::Result<void> add_encrypted_token(std::vector<std::uint8_t> /*encrypted_token*/) override {
    // In production, tokens are persisted to SQLite/JSON. Stub does nothing.
    return converge::common::Result<void>::success();
  }

  converge::common::Result<std::vector<std::vector<std::uint8_t>>> list_encrypted_tokens() const override {
    return converge::common::Result<std::vector<std::vector<std::uint8_t>>>::success({});
  }
};

} // namespace

namespace {

class NodeFinanceSync final : public INode {
public:
  std::string id() const override { return "NODE_FINANCE_SYNC"; }

  bool execute(AgentContext& ctx) override {
    // Phase 2 integration point:
    // - Node is stateless (no durable state), writes results to the blackboard.
    // - Secure Bridge Pattern: native layers inject real IVault + HTTP + persistence.
    auto vault = std::make_shared<StubVault>();
    auto http = converge::finance::make_default_client();
    auto store = std::make_shared<InMemoryTokenStore>();

    converge::finance::FinancialManager::Config cfg;
    cfg.plaid_client_id = "";
    cfg.plaid_secret = "";

    converge::finance::FinancialManager mgr(vault, http, store, cfg);

    auto accounts_r = mgr.get_all_accounts();
    if (!accounts_r.ok) {
      ctx.has_error = true;
      ctx.last_error_msg = accounts_r.error;
      ctx.put<std::string>("finance_status", "error");
      return false;
    }

    ctx.put<std::string>("finance_status", "ok");
    ctx.put<int>("accounts_count", static_cast<int>(accounts_r.value.size()));
    return true;
  }
};

} // namespace

std::shared_ptr<INode> make_node_finance_sync() {
  return std::make_shared<NodeFinanceSync>();
}

} // namespace converge::graph
