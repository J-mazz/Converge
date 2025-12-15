#include "omnisync/ml/llm_bridge.h"

namespace omnisync::ml {

std::string LlmBridge::respond(const std::string& prompt) const {
#if defined(OMNISYNC_WITH_LLAMA) && OMNISYNC_WITH_LLAMA
  // TODO: llama.cpp local inference for iOS.
  (void)prompt;
  return "LLM response (llama.cpp enabled): TODO";
#else
  // Lightweight fallback for scaffolding: keep it deterministic.
  return "(fallback) I’m not confident which module to route to yet. Try mentioning: news/rss, "
         "balances/credit, schedule/pdf/xlsx, or a social platform.";
#endif
}

} // namespace omnisync::ml
