#pragma once

#include <string>

namespace omnisync::finance {

// SECURITY CONTRACT:
// - Core must never persist access tokens.
// - Platform layer must store tokens using Android Keystore / iOS Keychain.
class TokenSink {
public:
  virtual ~TokenSink() = default;
  virtual void store_plaid_access_token(const std::string& access_token) = 0;
};

} // namespace omnisync::finance
