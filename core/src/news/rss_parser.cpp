#include "omnisync/news/rss.h"

namespace omnisync::news {

std::vector<omnisync::Article> RssParser::parse(const std::string& xml, const std::string& source) const {
#if defined(OMNISYNC_WITH_PUGIXML) && OMNISYNC_WITH_PUGIXML
  (void)xml;
  (void)source;
  // TODO: implement pugixml parsing, normalize Atom/RSS into Article.
  return {};
#else
  (void)xml;
  (void)source;
  return {};
#endif
}

} // namespace omnisync::news
