#pragma once

#include <string>

namespace omnisync::ml {

// Local LLM bridge. iOS uses llama.cpp; Android will JNI-bridge to Gemini Nano.
class LlmBridge {
public:
  // Produces a compact response string.
  std::string respond(const std::string& prompt) const;
};

} // namespace omnisync::ml
