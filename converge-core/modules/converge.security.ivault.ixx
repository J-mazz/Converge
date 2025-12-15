module;

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

export module converge.security.ivault;

export namespace converge::security {

class IVault {
public:
  virtual ~IVault() = default;

  virtual std::vector<std::uint8_t> encrypt(const std::string& plaintext) = 0;
  virtual std::optional<std::string> decrypt(const std::vector<std::uint8_t>& cipher_data) = 0;
};

} // namespace converge::security
