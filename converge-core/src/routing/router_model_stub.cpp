#if CONVERGE_USE_MODULES
module;

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

module converge.graph.model_factory;

import converge.graph.context;
import converge.graph.imodel;
#else
#include "converge/graph/model_factory.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#endif

namespace converge::graph {

namespace {
std::string to_lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
    return static_cast<char>(std::tolower(c));
  });
  return s;
}

class StubRouterModel final : public IModel {
public:
  std::string predict_next(const AgentContext& ctx,
                           const std::string& last_node_id,
                           bool last_success) override {
    if (!last_success) {
      return "NODE_RECOVERY_STRATEGY";
    }

    // Phase 4: linear ingestion flow (router-after-each-node).
    if (last_node_id == "NODE_INGEST_DOC") {
      return "NODE_ANALYZE_TEXT";
    }
    if (last_node_id == "NODE_ANALYZE_TEXT") {
      return "NODE_REVIEW_EVENTS";
    }

    // Entry routing: choose a first domain node based on user query keywords.
    // IMPORTANT: this is a stub; the real system uses ONNX heuristics.
    if (last_node_id == "NODE_ENTRY_ROUTER") {
      // If native UI provided a file payload, prioritize ingestion.
      if (ctx.get<std::vector<std::uint8_t>>("uploaded_file_bytes").has_value()) {
        return "NODE_INGEST_DOC";
      }

      const auto q = to_lower(ctx.user_query_raw);
      if (q.find("upload") != std::string::npos || q.find("pdf") != std::string::npos ||
          q.find("document") != std::string::npos || q.find("syllabus") != std::string::npos ||
          q.find("spreadsheet") != std::string::npos || q.find("xlsx") != std::string::npos ||
          q.find("csv") != std::string::npos) {
        return "NODE_INGEST_DOC";
      }
      if (q.find("rss") != std::string::npos || q.find("news") != std::string::npos ||
          q.find("headline") != std::string::npos || q.find("feed") != std::string::npos) {
        return "NODE_NEWS_FETCH";
      }
      if (q.find("bank") != std::string::npos || q.find("balance") != std::string::npos ||
          q.find("plaid") != std::string::npos || q.find("credit") != std::string::npos) {
        return "NODE_FINANCE_SYNC";
      }
      if (q.find("linkedin") != std::string::npos || q.find("instagram") != std::string::npos ||
          q.find("reddit") != std::string::npos || q.find("facebook") != std::string::npos ||
          q.find("social") != std::string::npos) {
        return "NODE_SOCIAL_SYNC";
      }
      // Default completion: nothing to do.
      return "NODE_GLOBAL_ERROR";
    }

    // After any successful domain node, end for now.
    return "NODE_GLOBAL_ERROR";
  }
};

} // namespace

// Factory used by app/tests. Keeps concrete model out of public headers.
std::shared_ptr<IModel> make_stub_router_model() {
  return std::make_shared<StubRouterModel>();
}

} // namespace converge::graph
