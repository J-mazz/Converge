#include "omnisync/social/social_manager.h"

#include <algorithm>

namespace omnisync::social {

void SocialManager::set_active(const std::string& service, bool active) {
  if (active) {
    active_.insert(service);
  } else {
    active_.erase(service);
  }
}

bool SocialManager::is_active(const std::string& service) const {
  return active_.find(service) != active_.end();
}

std::vector<std::string> SocialManager::active_services() const {
  std::vector<std::string> out;
  out.reserve(active_.size());
  for (const auto& s : active_) {
    out.push_back(s);
  }
  std::sort(out.begin(), out.end());
  return out;
}

} // namespace omnisync::social
