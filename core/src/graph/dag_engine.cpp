#include "omnisync/graph/dag_engine.h"

#include "omnisync/graph/dag_registry.h"
#include "omnisync/ml/llm_bridge.h"
#include "omnisync/ml/onnx_wrapper.h"

namespace omnisync::graph {

namespace {
constexpr float kMinConfidence = 0.55f;
}

void DagEngine::run(omnisync::Context& ctx) {
  ml::OnnxWrapper onnx;
  auto [intent, confidence] = onnx.classify_intent(ctx.user_query);

  ctx.routed_intent = intent;
  ctx.confidence = confidence;

  // Routing is NOT hard-coded via if/else chains; it is driven by the intent key
  // and the confidence score from the ONNX heuristic.
  auto node = DagRegistry::instance().create(intent);

  if (!node || confidence < kMinConfidence) {
    ml::LlmBridge llm;
    ctx.response_text = llm.respond(ctx.user_query);
    return;
  }

  node->execute(ctx);
}

std::string DagEngine::run_text(const std::string& user_query) {
  omnisync::Context ctx;
  ctx.user_query = user_query;
  run(ctx);
  return ctx.response_text;
}

} // namespace omnisync::graph
