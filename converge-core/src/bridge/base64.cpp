#if CONVERGE_USE_MODULES
module;

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

module converge.bridge.base64;
#else
#include "converge/bridge/base64.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>
#endif

namespace converge::bridge {

namespace {

int decode_char(unsigned char c) {
  if (c >= 'A' && c <= 'Z') return static_cast<int>(c - 'A');
  if (c >= 'a' && c <= 'z') return static_cast<int>(c - 'a') + 26;
  if (c >= '0' && c <= '9') return static_cast<int>(c - '0') + 52;
  if (c == '+') return 62;
  if (c == '/') return 63;
  return -1;
}

} // namespace

std::optional<std::vector<std::uint8_t>> base64_decode(const std::string& b64) {
  std::vector<std::uint8_t> out;
  out.reserve((b64.size() * 3) / 4);

  int val = 0;
  int valb = -8;

  for (unsigned char c : b64) {
    if (c == '=' || c == '\0') break;
    if (c == '\n' || c == '\r' || c == ' ' || c == '\t') continue;

    const int d = decode_char(c);
    if (d < 0) {
      return std::nullopt;
    }

    val = (val << 6) + d;
    valb += 6;
    if (valb >= 0) {
      out.push_back(static_cast<std::uint8_t>((val >> valb) & 0xFF));
      valb -= 8;
    }
  }

  return out;
}

} // namespace converge::bridge
