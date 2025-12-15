#if CONVERGE_USE_MODULES
module;

#include <cpr/cpr.h>

#include <exception>
#include <memory>
#include <string>
#include <utility>

module converge.finance.http_factory;

import converge.common.result;
import converge.finance.http;
#else
#include "converge/finance/http.hpp"
#include "converge/common/result.hpp"

#include <cpr/cpr.h>

#include <exception>
#include <memory>
#include <string>
#include <utility>
#endif

namespace converge::finance {

namespace {

class CprHttpClient final : public IHttpClient {
public:
  converge::common::Result<HttpResponse> get(const HttpRequest& req) override {
    return perform(req, /*is_post=*/false);
  }

  converge::common::Result<HttpResponse> post(const HttpRequest& req) override {
    return perform(req, /*is_post=*/true);
  }

private:
  static converge::common::Result<HttpResponse> perform(const HttpRequest& req, bool is_post) {
    try {
      cpr::Session session;
      session.SetUrl(cpr::Url{req.url});

      // Headers
      cpr::Header headers;
      for (const auto& kv : req.headers) {
        headers.insert({kv.first, kv.second});
      }
      if (!headers.empty()) {
        session.SetHeader(headers);
      }

      // Body (POST)
      if (is_post) {
        session.SetBody(cpr::Body{req.body});
      }

      // Timeout (10s)
      session.SetTimeout(cpr::Timeout{10000});

      cpr::Response r = is_post ? session.Post() : session.Get();

      if (r.error) {
        return converge::common::Result<HttpResponse>::failure(r.error.message);
      }

      HttpResponse resp;
      resp.status_code = static_cast<int>(r.status_code);
      resp.text = std::move(r.text);

      return converge::common::Result<HttpResponse>::success(std::move(resp));
    } catch (const std::exception& e) {
      return converge::common::Result<HttpResponse>::failure(std::string("cpr exception: ") + e.what());
    } catch (...) {
      return converge::common::Result<HttpResponse>::failure("cpr exception: unknown");
    }
  }
};

} // namespace

std::shared_ptr<IHttpClient> make_cpr_http_client() {
  return std::make_shared<CprHttpClient>();
}

} // namespace converge::finance
