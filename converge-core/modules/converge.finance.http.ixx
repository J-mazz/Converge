module;

#include <map>
#include <string>

export module converge.finance.http;

import converge.common.result;

export namespace converge::finance {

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
