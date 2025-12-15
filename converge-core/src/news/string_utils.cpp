#if CONVERGE_USE_MODULES
module;

#include <cctype>
#include <string>

module converge.news.string_utils;
#else
#include "converge/news/string_utils.hpp"

#include <cctype>
#endif

namespace converge::news::StringUtils {

std::string strip_tags(const std::string& input) {
  // Simple state machine: copy characters only when not inside <...>.
  std::string out;
  out.reserve(input.size());

  bool in_tag = false;
  for (char c : input) {
    if (c == '<') {
      in_tag = true;
      continue;
    }
    if (c == '>') {
      in_tag = false;
      continue;
    }
    if (!in_tag) {
      out.push_back(c);
    }
  }

  return out;
}

std::string normalize_whitespace(const std::string& input) {
  std::string out;
  out.reserve(input.size());

  bool last_was_space = false;
  for (unsigned char uc : input) {
    char c = static_cast<char>(uc);
    if (std::isspace(uc)) {
      if (!last_was_space) {
        out.push_back(' ');
        last_was_space = true;
      }
    } else {
      out.push_back(c);
      last_was_space = false;
    }
  }

  // Trim leading/trailing space
  while (!out.empty() && out.front() == ' ') {
    out.erase(out.begin());
  }
  while (!out.empty() && out.back() == ' ') {
    out.pop_back();
  }

  return out;
}

} // namespace converge::news::StringUtils
