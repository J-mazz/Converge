#pragma once

#if CONVERGE_USE_MODULES
import converge.finance.token_store;
#else

#include "converge/common/result.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace converge::finance {

class ITokenStore {
public:
  virtual ~ITokenStore() = default;

  virtual converge::common::Result<void> add_encrypted_token(std::vector<std::uint8_t> encrypted_token) = 0;
  virtual converge::common::Result<std::vector<std::vector<std::uint8_t>>> list_encrypted_tokens() const = 0;
};

// Minimal JSON-on-disk store.
// Stores tokens as hex strings. (Not plaintext; bytes are already encrypted.)
class JsonTokenStore final : public ITokenStore {
public:
  explicit JsonTokenStore(std::string path);

  converge::common::Result<void> add_encrypted_token(std::vector<std::uint8_t> encrypted_token) override;
  converge::common::Result<std::vector<std::vector<std::uint8_t>>> list_encrypted_tokens() const override;

private:
  std::string path_;
};

} // namespace converge::finance

#endif
