#if CONVERGE_USE_MODULES
module;

#include <memory>
#include <string>
#include <utility>
#include <vector>

module converge.nodes.domain_nodes;

import converge.graph.context;
import converge.graph.inode;
import converge.finance.http_factory;
import converge.news.news_aggregator;
import converge.news.models;
#else
#include "converge/graph/inode.hpp"

#include "converge/finance/http_factory.hpp"

#include "converge/news/news_aggregator.hpp"

#include "converge/nodes/domain_nodes.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>
#endif

namespace converge::graph {

namespace {

class NodeNewsFetch final : public INode {
public:
  std::string id() const override { return "NODE_NEWS_FETCH"; }

  bool execute(AgentContext& ctx) override {
    // Phase 6 safety:
    // Avoid making real network calls unless the app explicitly enables it.
    // This keeps unit tests deterministic and allows UIs to opt-in.
    const int net_enabled = ctx.get<int>("network_enabled").value_or(0);
    if (net_enabled != 1) {
      ctx.put<std::string>("news_status", "disabled");
      ctx.put<int>("news_count", 0);
      ctx.put<std::string>("news_feed_json", "[]");
      return true;
    }

    // 1) Category preference is typically extracted by LLM/heuristics into the blackboard.
    converge::news::Preferences prefs;
    if (auto cat = ctx.get<std::string>("intent_category")) {
      prefs.category = *cat;
    }

    // Example: simple opt-out words.
    if (auto blocked = ctx.get<std::string>("news_block_term")) {
      prefs.blocked_terms.push_back(*blocked);
    }

    // 2) Fetch all feeds asynchronously.
    std::vector<converge::news::FeedSource> sources = {
        {.name = "Example", .rss_url = "https://example.com/rss", .categories = {"tech"}},
    };

    auto http = converge::finance::make_default_client();
    converge::news::NewsAggregator agg(http, sources);

    auto r = agg.fetch_all(prefs);
    if (!r.ok) {
      ctx.has_error = true;
      ctx.last_error_msg = r.error;
      ctx.put<std::string>("news_status", "error");
      return false;
    }

    ctx.put<std::string>("news_status", "ok");
    ctx.put<int>("news_count", static_cast<int>(r.value.size()));
    ctx.put<std::string>("news_feed_json", converge::news::articles_to_json(r.value));
    return !r.value.empty();
  }
};

} // namespace

std::shared_ptr<INode> make_node_news_fetch() {
  return std::make_shared<NodeNewsFetch>();
}

} // namespace converge::graph
