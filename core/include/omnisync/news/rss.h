#pragma once

#include "omnisync/types.h"

#include <string>
#include <vector>

namespace omnisync::news {

class RssFetcher {
public:
  // Fetches raw XML from a URL. Scaffold returns an empty string.
  std::string fetch_xml(const std::string& url) const;
};

class RssParser {
public:
  // Normalizes RSS/Atom XML into a common Article model.
  // Scaffold returns an empty list.
  std::vector<omnisync::Article> parse(const std::string& xml, const std::string& source) const;
};

} // namespace omnisync::news
