module;

#include <memory>

export module converge.finance.http_factory;

import converge.finance.http;

export namespace converge::finance {

// Creates the platform-appropriate HTTP client.
//
// Phase 6:
// - If CONVERGE_NETWORK_WITH_CPR=1, this returns a real libcpr-backed client.
// - Otherwise, returns a safe "disabled" client that never performs I/O.
std::shared_ptr<IHttpClient> make_default_client();

} // namespace converge::finance
