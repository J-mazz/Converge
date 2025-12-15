#include <gtest/gtest.h>

#include <string>

#if CONVERGE_USE_MODULES
import converge.bridge.app_controller;
#else
#include "converge/bridge/app_controller.hpp"
#endif

namespace converge::bridge {

TEST(AppController, DispatchUserQueryPublishesState) {
  AppController controller;
  controller.initialize("/tmp");

  std::string observed;
  controller.observe_state([&](const std::string& json_state) { observed = json_state; });

  controller.dispatch_action(R"({"type":"USER_QUERY","payload":"news"})");

  const auto state = controller.last_state_json();
  EXPECT_FALSE(state.empty());

  // Should contain at least the user message.
  EXPECT_NE(state.find("news"), std::string::npos);
  EXPECT_FALSE(observed.empty());
}

TEST(AppController, InvalidJsonActionDoesNotCrash) {
  AppController controller;
  controller.initialize("/tmp");

  controller.dispatch_action("{not-json");

  const auto state = controller.last_state_json();
  EXPECT_NE(state.find("Invalid action JSON"), std::string::npos);
}

} // namespace converge::bridge
