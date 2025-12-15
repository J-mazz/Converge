#pragma once

// Transitional header: prefer modules when enabled.
#if CONVERGE_USE_MODULES
import converge.finance.http;
#else

#include "converge/common/result.hpp"

#include <map>
#include <string>

namespace converge::finance {

struct HttpRequest {
  std::string url;
  std::string body;
  std::map<std::string, std::string> headers;
};

struct HttpResponse {
  int status_code = 0;
  std::string text;
};

class IHttpClient {
public:
  virtual ~IHttpClient() = default;

  virtual converge::common::Result<HttpResponse> get(const HttpRequest& req) {
    return post(req);
  }

  virtual converge::common::Result<HttpResponse> post(const HttpRequest& req) = 0;
};

} // namespace converge::finance

#endif
