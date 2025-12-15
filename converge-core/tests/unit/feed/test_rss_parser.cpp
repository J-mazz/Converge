#include <gtest/gtest.h>

#include <fstream>
#include <sstream>
#include <string>

#if CONVERGE_USE_MODULES
import converge.news.rss_parser;
import converge.news.string_utils;
#else
#include "converge/news/rss_parser.hpp"
#include "converge/news/string_utils.hpp"
#endif

namespace converge::news {

namespace {
std::string slurp(const char* path) {
  std::ifstream in(path);
  std::ostringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

} // namespace

TEST(StringUtils, StripTagsAndNormalizeWhitespace) {
  const std::string html = "<p>Hello<br/>  <b>world</b></p>";
  auto stripped = StringUtils::strip_tags(html);
  auto norm = StringUtils::normalize_whitespace(stripped);
  EXPECT_EQ(norm, "Hello world");
}

TEST(RssParser, ParsesRssAndNormalizesSummaries) {
  const std::string asset_path = std::string(CONVERGE_TEST_FEED_ASSETS_DIR) + "/mock_feed.xml";
  const std::string xml = slurp(asset_path.c_str());
  ASSERT_FALSE(xml.empty());

  auto articles = RssParser::parse(xml, "TechCrunch");

  EXPECT_GE(articles.size(), 1u);
  EXPECT_EQ(articles[0].source_name, "TechCrunch");
  EXPECT_FALSE(articles[0].id.empty());
  EXPECT_FALSE(articles[0].title.empty());
  EXPECT_FALSE(articles[0].url.empty());

  // Summary should have tags stripped.
  EXPECT_EQ(articles[0].summary.find('<'), std::string::npos);
  EXPECT_EQ(articles[0].summary.find('>'), std::string::npos);
}

} // namespace converge::news
