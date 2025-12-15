#pragma once

#if CONVERGE_USE_MODULES
import converge.news.rss_parser;
#else

#include "converge/news/models.hpp"

#include <string>
#include <vector>

namespace converge::news {

class RssParser {
public:
  // Pure function: Raw XML -> Vector of Articles.
  // Must not throw; returns empty on parse failure.
  static std::vector<Article> parse(const std::string& xml_content, const std::string& source_name);
};

} // namespace converge::news

#endif
