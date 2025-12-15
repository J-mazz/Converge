#pragma once

#include <string>
#include <utility>

namespace omnisync::ml {

// A tiny heuristic classifier interface.
// In the real implementation, this wraps ONNX Runtime and uses NNAPI/CoreML EPs.
class OnnxWrapper {
public:
  // Returns {intent_key, confidence}.
  std::pair<std::string, float> classify_intent(const std::string& user_query) const;
};

} // namespace omnisync::ml
