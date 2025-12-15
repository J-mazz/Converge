#pragma once

#if CONVERGE_USE_MODULES
import converge.social.social_manager;
#else

#include "converge/common/result.hpp"

#include <map>
#include <optional>
#include <string>
#include <vector>

namespace converge::social {

enum class Platform {
  X,
  LinkedIn,
  Indeed,
  Facebook,
  Instagram,
  Reddit,
};

struct AuthToken {
  // Placeholder token container.
  // In production, store encrypted bytes via IVault (secure bridge) similarly to finance.
  std::string opaque;
};

struct SocialAccount {
  Platform platform;
  std::string username;
  bool is_connected = false;
};

class SocialManager {
public:
  SocialManager();

  // Returns list of platforms for the UI Dropdown.
  // Filters out platforms that are already connected.
  std::vector<Platform> get_available_platforms() const;

  // Returns current accounts (connected + disconnected).
  std::vector<SocialAccount> list_accounts() const;

  // Registers a new connection (called after UI OAuth success).
  void register_account(Platform p, std::string username, std::optional<AuthToken> token = std::nullopt);

  // Disconnects a platform.
  void unregister_account(Platform p);

  // Persistence (simple file store; not security-sensitive in Phase 3 scaffold).
  converge::common::Result<void> load_from_disk(const std::string& path);
  converge::common::Result<void> save_to_disk(const std::string& path) const;

  static std::string platform_to_string(Platform p);
  static std::optional<Platform> platform_from_string(const std::string& s);

private:
  // Extensibility rule: map<Platform, AuthToken>
  std::map<Platform, AuthToken> tokens_;
  std::map<Platform, SocialAccount> accounts_;
};

} // namespace converge::social

#endif
