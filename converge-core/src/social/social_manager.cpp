#if CONVERGE_USE_MODULES
module;

#include <fstream>

module converge.social.social_manager;
#else
#include "converge/social/social_manager.hpp"

#include <fstream>
#endif

namespace converge::social {

SocialManager::SocialManager() {
  // Initialize all platforms as disconnected.
  for (Platform p : {Platform::X, Platform::LinkedIn, Platform::Indeed, Platform::Facebook, Platform::Instagram, Platform::Reddit}) {
    accounts_[p] = SocialAccount{p, "", false};
  }
}

std::vector<Platform> SocialManager::get_available_platforms() const {
  std::vector<Platform> out;
  for (const auto& [p, acct] : accounts_) {
    if (!acct.is_connected) {
      out.push_back(p);
    }
  }
  return out;
}

std::vector<SocialAccount> SocialManager::list_accounts() const {
  std::vector<SocialAccount> out;
  out.reserve(accounts_.size());
  for (const auto& [_, acct] : accounts_) {
    out.push_back(acct);
  }
  return out;
}

void SocialManager::register_account(Platform p, std::string username, std::optional<AuthToken> token) {
  auto& acct = accounts_[p];
  acct.platform = p;
  acct.username = std::move(username);
  acct.is_connected = true;

  if (token.has_value()) {
    tokens_[p] = std::move(*token);
  }
}

void SocialManager::unregister_account(Platform p) {
  auto& acct = accounts_[p];
  acct.platform = p;
  acct.username.clear();
  acct.is_connected = false;
  tokens_.erase(p);
}

converge::common::Result<void> SocialManager::load_from_disk(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    // missing file treated as empty state
    return converge::common::Result<void>::success();
  }

  // Format: one account per line: platform|username|connected
  std::string line;
  while (std::getline(in, line)) {
    if (line.empty()) continue;

    auto p1 = line.find('|');
    auto p2 = (p1 == std::string::npos) ? std::string::npos : line.find('|', p1 + 1);
    if (p1 == std::string::npos || p2 == std::string::npos) {
      continue;
    }

    auto plat_s = line.substr(0, p1);
    auto username = line.substr(p1 + 1, p2 - (p1 + 1));
    auto connected_s = line.substr(p2 + 1);

    auto plat = platform_from_string(plat_s);
    if (!plat.has_value()) {
      continue;
    }

    const bool connected = (connected_s == "1" || connected_s == "true");
    accounts_[*plat] = SocialAccount{*plat, username, connected};
  }

  return converge::common::Result<void>::success();
}

converge::common::Result<void> SocialManager::save_to_disk(const std::string& path) const {
  std::ofstream out(path, std::ios::trunc);
  if (!out) {
    return converge::common::Result<void>::failure("failed to open social state file");
  }

  for (const auto& [p, acct] : accounts_) {
    out << platform_to_string(p) << "|" << acct.username << "|" << (acct.is_connected ? "1" : "0") << "\n";
  }

  return converge::common::Result<void>::success();
}

std::string SocialManager::platform_to_string(Platform p) {
  switch (p) {
    case Platform::X: return "X";
    case Platform::LinkedIn: return "LinkedIn";
    case Platform::Indeed: return "Indeed";
    case Platform::Facebook: return "Facebook";
    case Platform::Instagram: return "Instagram";
    case Platform::Reddit: return "Reddit";
  }
  return "Unknown";
}

std::optional<Platform> SocialManager::platform_from_string(const std::string& s) {
  if (s == "X") return Platform::X;
  if (s == "LinkedIn") return Platform::LinkedIn;
  if (s == "Indeed") return Platform::Indeed;
  if (s == "Facebook") return Platform::Facebook;
  if (s == "Instagram") return Platform::Instagram;
  if (s == "Reddit") return Platform::Reddit;
  return std::nullopt;
}

} // namespace converge::social
