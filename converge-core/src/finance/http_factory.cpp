#if CONVERGE_USE_MODULES
module;

#include <memory>
#include <string>

module converge.finance.http_factory;

import converge.common.result;
import converge.finance.http;
#else
#include "converge/finance/http_factory.hpp"

// NOTE: http_factory.hpp includes converge/finance/http.hpp which is a
// transitional header that imports modules when enabled.

#include <memory>
#include <string>
#endif

namespace converge::finance {

namespace {

class DisabledHttpClient final : public IHttpClient {
public:
  converge::common::Result<HttpResponse> get(const HttpRequest& /*req*/) override {
    return converge::common::Result<HttpResponse>::failure("network disabled (built without CPR)");
  }

  converge::common::Result<HttpResponse> post(const HttpRequest& /*req*/) override {
    return converge::common::Result<HttpResponse>::failure("network disabled (built without CPR)");
  }
};

} // namespace

#if CONVERGE_NETWORK_WITH_CPR
std::shared_ptr<IHttpClient> make_cpr_http_client();
#endif

std::shared_ptr<IHttpClient> make_default_client() {
#if CONVERGE_NETWORK_WITH_CPR
  if (auto c = make_cpr_http_client()) {
    return c;
  }
#endif
  return std::make_shared<DisabledHttpClient>();
}

} // namespace converge::finance
