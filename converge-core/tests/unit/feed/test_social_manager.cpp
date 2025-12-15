#include <gtest/gtest.h>

#if CONVERGE_USE_MODULES
import converge.social.social_manager;
#else
#include "converge/social/social_manager.hpp"
#endif

namespace converge::social {

TEST(SocialManager, AvailablePlatformsExcludeConnected) {
  SocialManager mgr;

  auto before = mgr.get_available_platforms();
  EXPECT_GE(before.size(), 6u);

  mgr.register_account(Platform::LinkedIn, "alice");
  auto after = mgr.get_available_platforms();

  // LinkedIn should no longer be available
  for (auto p : after) {
    EXPECT_NE(p, Platform::LinkedIn);
  }
}

} // namespace converge::social
