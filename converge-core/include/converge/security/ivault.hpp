#pragma once

// Transitional header: prefer modules when enabled.
#if CONVERGE_USE_MODULES
import converge.security.ivault;
#else

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace converge::security {

class IVault {
public:
  virtual ~IVault() = default;

  virtual std::vector<std::uint8_t> encrypt(const std::string& plaintext) = 0;
  virtual std::optional<std::string> decrypt(const std::vector<std::uint8_t>& cipher_data) = 0;
};

} // namespace converge::security

#endif
