#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace omnisync {

struct Article {
  std::string id;
  std::string title;
  std::string url;
  std::string source;
  std::string published_at_iso8601;
  std::string summary;
};

struct Account {
  std::string institution;
  std::string name;
  double balance = 0.0;
  std::string currency = "USD";
};

struct CreditScore {
  int score = 0;
  std::string bureau;
  std::string as_of_iso8601;
};

struct Context {
  // Raw user intent input.
  std::string user_query;

  // Heuristic classifier output.
  std::string routed_intent;
  float confidence = 0.0f;

  // Node/LLM output.
  std::string response_text;

  // Optional data payloads for UI.
  std::vector<Article> articles;
  std::vector<Account> accounts;
  std::optional<CreditScore> credit_score;
};

} // namespace omnisync
