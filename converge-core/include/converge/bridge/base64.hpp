#pragma once

#if CONVERGE_USE_MODULES
import converge.bridge.base64;
#else

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace converge::bridge {

// Minimal base64 decode for passing binary payloads (documents) through JSON.
// Returns nullopt on invalid input.
std::optional<std::vector<std::uint8_t>> base64_decode(const std::string& b64);

} // namespace converge::bridge

#endif
