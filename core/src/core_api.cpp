#include "omnisync/core_api.h"

namespace omnisync {

std::string CoreApi::handle_query(const std::string& user_query) {
  return dag_.run_text(user_query);
}

omnisync::social::SocialManager& CoreApi::social() {
  return social_;
}

} // namespace omnisync
