#pragma once

#if CONVERGE_USE_MODULES
import converge.news.models;
#else

#include <cstdint>
#include <string>
#include <vector>

namespace converge::news {

struct Article {
  std::string id; // Hash of URL to prevent duplicates
  std::string title;
  std::string summary;
  std::string source_name; // e.g., "TechCrunch"
  std::string url;
  std::uint64_t timestamp = 0; // Unix epoch

  // Optional: image URL passed through to native UI for caching (Glide/Kingfisher).
  std::string image_url;
};

struct FeedSource {
  std::string name;
  std::string rss_url;
  std::vector<std::string> categories; // e.g., ["tech", "ai"]
};

} // namespace converge::news

#endif
