#if CONVERGE_USE_MODULES
module;

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

module converge.finance.token_store;

import converge.common.result;
#else
#include "converge/finance/token_store.hpp"

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#endif

namespace converge::finance {

namespace {

std::string hex_encode(const std::vector<std::uint8_t>& bytes) {
  static const char* kHex = "0123456789abcdef";
  std::string out;
  out.reserve(bytes.size() * 2);
  for (std::uint8_t b : bytes) {
    out.push_back(kHex[(b >> 4) & 0xF]);
    out.push_back(kHex[(b >> 0) & 0xF]);
  }
  return out;
}

converge::common::Result<std::vector<std::uint8_t>> hex_decode(const std::string& s) {
  auto nyb = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
  };

  if ((s.size() % 2) != 0) {
    return converge::common::Result<std::vector<std::uint8_t>>::failure("invalid hex length");
  }

  std::vector<std::uint8_t> out;
  out.reserve(s.size() / 2);
  for (std::size_t i = 0; i < s.size(); i += 2) {
    int hi = nyb(s[i]);
    int lo = nyb(s[i + 1]);
    if (hi < 0 || lo < 0) {
      return converge::common::Result<std::vector<std::uint8_t>>::failure("invalid hex character");
    }
    out.push_back(static_cast<std::uint8_t>((hi << 4) | lo));
  }
  return converge::common::Result<std::vector<std::uint8_t>>::success(std::move(out));
}

} // namespace

JsonTokenStore::JsonTokenStore(std::string path) : path_(std::move(path)) {}

converge::common::Result<void> JsonTokenStore::add_encrypted_token(std::vector<std::uint8_t> encrypted_token) {
  // Format (very small + robust): one hex blob per line.
  // This is not plaintext: bytes are already encrypted via IVault.
  std::ofstream out(path_, std::ios::app);
  if (!out) {
    return converge::common::Result<void>::failure("failed to open token store for append");
  }

  out << hex_encode(encrypted_token) << "\n";
  if (!out.good()) {
    return converge::common::Result<void>::failure("failed to write token store");
  }

  return converge::common::Result<void>::success();
}

converge::common::Result<std::vector<std::vector<std::uint8_t>>> JsonTokenStore::list_encrypted_tokens() const {
  std::ifstream in(path_);
  if (!in) {
    // Treat missing store as empty.
    return converge::common::Result<std::vector<std::vector<std::uint8_t>>>::success({});
  }

  std::vector<std::vector<std::uint8_t>> tokens;
  std::string line;
  while (std::getline(in, line)) {
    if (line.empty()) {
      continue;
    }
    auto decoded = hex_decode(line);
    if (!decoded.ok) {
      return converge::common::Result<std::vector<std::vector<std::uint8_t>>>::failure(
          "failed to parse token store: " + decoded.error);
    }
    tokens.push_back(std::move(decoded.value));
  }

  return converge::common::Result<std::vector<std::vector<std::uint8_t>>>::success(std::move(tokens));
}

} // namespace converge::finance
