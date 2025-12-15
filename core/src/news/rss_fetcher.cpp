#include "omnisync/news/rss.h"

namespace omnisync::news {

std::string RssFetcher::fetch_xml(const std::string& url) const {
#if defined(OMNISYNC_WITH_CPR) && OMNISYNC_WITH_CPR
  (void)url;
  // TODO: implement async HTTP fetch using cpr.
  return {};
#else
  (void)url;
  return {};
#endif
}

} // namespace omnisync::news
