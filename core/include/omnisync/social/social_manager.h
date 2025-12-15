#pragma once

#include <string>
#include <unordered_set>
#include <vector>

namespace omnisync::social {

// Shell module: platform layer handles OAuth; core tracks which services are active.
class SocialManager {
public:
  void set_active(const std::string& service, bool active);
  bool is_active(const std::string& service) const;
  std::vector<std::string> active_services() const;

private:
  std::unordered_set<std::string> active_;
};

} // namespace omnisync::social
