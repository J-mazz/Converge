#include "omnisync/graph/dag_registry.h"

#include "omnisync/news/rss.h"

#include <string>

namespace omnisync::graph {

class NewsFetchNode final : public GraphNode {
public:
  std::string name() const override { return "NewsFetchNode"; }

  void execute(omnisync::Context& ctx) override {
    // Scaffold: fetch/parse is stubbed unless deps are enabled.
    news::RssFetcher fetcher;
    news::RssParser parser;

    // Example sources; native UI can provide user preferences later.
    const std::string url = "https://example.com/rss";
    const std::string xml = fetcher.fetch_xml(url);
    ctx.articles = parser.parse(xml, "example");

    ctx.response_text = "News fetch (scaffold): provide RSS sources in preferences; fetched " +
                        std::to_string(ctx.articles.size()) + " articles.";
  }
};

OMNISYNC_REGISTER_NODE("news_fetch", NewsFetchNode)

} // namespace omnisync::graph
