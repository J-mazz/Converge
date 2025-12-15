#pragma once

#if CONVERGE_USE_MODULES
import converge.news.news_aggregator;
#else

#include "converge/common/result.hpp"
#include "converge/finance/http.hpp"
#include "converge/news/models.hpp"

#include <memory>
#include <string>
#include <vector>

namespace converge::news {

struct Preferences {
  // If non-empty, only include articles whose feed source contains this category.
  // (Scaffold: category matching is basic string matching.)
  std::string category;

  // If non-empty, exclude articles if the title/summary contains any of these terms.
  std::vector<std::string> blocked_terms;
};

class NewsAggregator {
public:
  NewsAggregator(std::shared_ptr<converge::finance::IHttpClient> http, std::vector<FeedSource> sources);

  // Fetches all sources in parallel, parses/normalizes, then filters.
  converge::common::Result<std::vector<Article>> fetch_all(const Preferences& prefs);

private:
  std::shared_ptr<converge::finance::IHttpClient> http_;
  std::vector<FeedSource> sources_;
};

// Serialize to JSON for the native bridge.
// NOTE: image downloading/caching is handled by native UI.
std::string articles_to_json(const std::vector<Article>& articles);

} // namespace converge::news

#endif
