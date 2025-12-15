module;

#include <string>

export module converge.news.string_utils;

export namespace converge::news::StringUtils {

// Strips basic HTML/XML tags (e.g., <p>, <br/>, <a href=...>) from a description field.
// This is intentionally conservative and must never throw.
std::string strip_tags(const std::string& input);

// Collapses runs of whitespace into single spaces and trims ends.
std::string normalize_whitespace(const std::string& input);

} // namespace converge::news::StringUtils
