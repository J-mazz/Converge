#if CONVERGE_USE_MODULES
module;

#include <algorithm>
#include <cctype>
#include <future>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

module converge.news.news_aggregator;

import converge.news.rss_parser;
#else
#include "converge/news/news_aggregator.hpp"

#include "converge/news/rss_parser.hpp"

#include <algorithm>
#include <cctype>
#include <future>
#include <unordered_set>
#endif

namespace converge::news {

namespace {

std::string to_lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
    return static_cast<char>(std::tolower(c));
  });
  return s;
}

bool contains_ci(const std::string& haystack, const std::string& needle) {
  const auto h = to_lower(haystack);
  const auto n = to_lower(needle);
  return h.find(n) != std::string::npos;
}

bool source_matches_category(const FeedSource& src, const std::string& category) {
  if (category.empty()) {
    return true;
  }
  for (const auto& c : src.categories) {
    if (to_lower(c) == to_lower(category)) {
      return true;
    }
  }
  return false;
}

} // namespace

NewsAggregator::NewsAggregator(std::shared_ptr<converge::finance::IHttpClient> http, std::vector<FeedSource> sources)
    : http_(std::move(http)), sources_(std::move(sources)) {}

converge::common::Result<std::vector<Article>> NewsAggregator::fetch_all(const Preferences& prefs) {
  if (!http_) {
    return converge::common::Result<std::vector<Article>>::failure("http client not configured");
  }

  // Spawn parallel requests (std::async). This keeps Phase 3 portable.
  std::vector<std::future<converge::common::Result<std::vector<Article>>>> futs;

  for (const auto& src : sources_) {
    if (!source_matches_category(src, prefs.category)) {
      continue;
    }

    futs.emplace_back(std::async(std::launch::async, [this, src]() {
      converge::finance::HttpRequest req;
      req.url = src.rss_url;
      auto resp = http_->get(req);
      if (!resp.ok) {
        return converge::common::Result<std::vector<Article>>::failure(resp.error);
      }
      if (resp.value.status_code != 200) {
        return converge::common::Result<std::vector<Article>>::failure("http " + std::to_string(resp.value.status_code));
      }

      auto articles = RssParser::parse(resp.value.text, src.name);
      return converge::common::Result<std::vector<Article>>::success(std::move(articles));
    }));
  }

  std::vector<Article> out;
  std::unordered_set<std::string> seen_ids;

  for (auto& f : futs) {
    auto r = f.get();
    if (!r.ok) {
      // Degrade gracefully: skip failed feeds.
      continue;
    }
    for (auto& a : r.value) {
      if (a.id.empty() || seen_ids.insert(a.id).second) {
        out.push_back(std::move(a));
      }
    }
  }

  // Preference filter: block terms.
  if (!prefs.blocked_terms.empty()) {
    out.erase(
        std::remove_if(out.begin(), out.end(), [&](const Article& a) {
          for (const auto& term : prefs.blocked_terms) {
            if (contains_ci(a.title, term) || contains_ci(a.summary, term)) {
              return true;
            }
          }
          return false;
        }),
        out.end());
  }

  return converge::common::Result<std::vector<Article>>::success(std::move(out));
}

namespace {

std::string json_escape(const std::string& s) {
  std::string out;
  out.reserve(s.size() + 8);
  for (char c : s) {
    switch (c) {
      case '\\': out += "\\\\"; break;
      case '"': out += "\\\""; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default: out.push_back(c); break;
    }
  }
  return out;
}

} // namespace

std::string articles_to_json(const std::vector<Article>& articles) {
  std::string out;
  out += "[";
  bool first = true;
  for (const auto& a : articles) {
    if (!first) out += ",";
    first = false;
    out += "{";
    out += "\"id\":\"" + json_escape(a.id) + "\",";
    out += "\"title\":\"" + json_escape(a.title) + "\",";
    out += "\"summary\":\"" + json_escape(a.summary) + "\",";
    out += "\"source_name\":\"" + json_escape(a.source_name) + "\",";
    out += "\"url\":\"" + json_escape(a.url) + "\",";
    out += "\"timestamp\":" + std::to_string(a.timestamp);
    if (!a.image_url.empty()) {
      out += ",\"image_url\":\"" + json_escape(a.image_url) + "\"";
    }
    out += "}";
  }
  out += "]";
  return out;
}

} // namespace converge::news
