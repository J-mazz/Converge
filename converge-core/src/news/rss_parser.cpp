#if CONVERGE_USE_MODULES
module;

#include <chrono>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#if defined(CONVERGE_FEED_WITH_PUGIXML) && CONVERGE_FEED_WITH_PUGIXML
  #include <pugixml.hpp>
  #define CONVERGE_HAS_PUGIXML 1
#else
  #define CONVERGE_HAS_PUGIXML 0
#endif

module converge.news.rss_parser;

import converge.news.models;
import converge.news.string_utils;
#else
#include "converge/news/rss_parser.hpp"

#include "converge/news/string_utils.hpp"

#include <chrono>
#include <functional>

#if defined(CONVERGE_FEED_WITH_PUGIXML) && CONVERGE_FEED_WITH_PUGIXML
  #include <pugixml.hpp>
  #define CONVERGE_HAS_PUGIXML 1
#else
  #define CONVERGE_HAS_PUGIXML 0
#endif
#endif

namespace converge::news {

namespace {

std::uint64_t now_epoch_seconds() {
  using namespace std::chrono;
  return static_cast<std::uint64_t>(duration_cast<seconds>(system_clock::now().time_since_epoch()).count());
}

std::string hash_id_from_url(const std::string& url) {
  return std::to_string(std::hash<std::string>{}(url));
}

#if CONVERGE_HAS_PUGIXML

std::string child_value_fallback(pugi::xml_node node, const char* a, const char* b) {
  if (auto c = node.child(a); c) {
    return c.child_value();
  }
  if (auto c = node.child(b); c) {
    return c.child_value();
  }
  return {};
}

#endif

} // namespace

std::vector<Article> RssParser::parse(const std::string& xml_content, const std::string& source_name) {
  try {
#if CONVERGE_HAS_PUGIXML
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_string(xml_content.c_str());
    if (!result) {
      return {};
    }

    std::vector<Article> articles;

    // RSS 2.0: <rss><channel><item>
    if (auto rss = doc.child("rss")) {
      auto channel = rss.child("channel");
      for (auto item : channel.children("item")) {
        Article a;
        a.title = item.child_value("title");
        a.summary = item.child_value("description");
        a.url = item.child_value("link");
        a.source_name = source_name;
        a.timestamp = now_epoch_seconds();

        a.summary = StringUtils::normalize_whitespace(StringUtils::strip_tags(a.summary));
        a.id = hash_id_from_url(a.url);

        // Optional common image tags
        if (auto enclosure = item.child("enclosure")) {
          if (auto url_attr = enclosure.attribute("url")) {
            a.image_url = url_attr.value();
          }
        }

        if (!a.url.empty() && !a.title.empty()) {
          articles.push_back(std::move(a));
        }
      }
      return articles;
    }

    // Atom 1.0: <feed xmlns="http://www.w3.org/2005/Atom"><entry>
    if (auto feed = doc.child("feed")) {
      for (auto entry : feed.children("entry")) {
        Article a;
        a.title = entry.child_value("title");

        // Atom content/summary may differ.
        a.summary = child_value_fallback(entry, "summary", "content");

        // Find link rel="alternate" or first link with href.
        for (auto link : entry.children("link")) {
          auto href = link.attribute("href");
          if (!href) continue;
          auto rel = link.attribute("rel");
          if (!rel || std::string(rel.value()) == "alternate") {
            a.url = href.value();
            break;
          }
          if (a.url.empty()) {
            a.url = href.value();
          }
        }

        a.source_name = source_name;
        a.timestamp = now_epoch_seconds();
        a.summary = StringUtils::normalize_whitespace(StringUtils::strip_tags(a.summary));
        a.id = hash_id_from_url(a.url);

        if (!a.url.empty() && !a.title.empty()) {
          articles.push_back(std::move(a));
        }
      }
      return articles;
    }

    return {};
#else
    (void)xml_content;
    (void)source_name;
    return {};
#endif
  } catch (...) {
    return {};
  }
}

} // namespace converge::news
