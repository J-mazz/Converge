#include "omnisync/ml/onnx_wrapper.h"

#include <algorithm>
#include <cctype>

namespace omnisync::ml {

namespace {
std::string to_lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
    return static_cast<char>(std::tolower(c));
  });
  return s;
}

bool contains(const std::string& haystack, const std::string& needle) {
  return haystack.find(needle) != std::string::npos;
}
} // namespace

std::pair<std::string, float> OnnxWrapper::classify_intent(const std::string& user_query) const {
  // Placeholder heuristic. Replace with ONNX Runtime session & EP config:
  // - Android: NNAPI
  // - iOS: CoreML
  const auto q = to_lower(user_query);

  if (contains(q, "rss") || contains(q, "news") || contains(q, "headline")) {
    return {"news_fetch", 0.82f};
  }
  if (contains(q, "bank") || contains(q, "balance") || contains(q, "plaid") || contains(q, "credit")) {
    return {"financial_audit", 0.78f};
  }
  if (contains(q, "calendar") || contains(q, "schedule") || contains(q, "pdf") || contains(q, "xlsx") ||
      contains(q, "csv")) {
    return {"schedule_parse", 0.74f};
  }
  if (contains(q, "linkedin") || contains(q, "instagram") || contains(q, "reddit") || contains(q, "facebook") ||
      contains(q, "social")) {
    return {"social_sync", 0.72f};
  }

  return {"unknown", 0.35f};
}

} // namespace omnisync::ml
