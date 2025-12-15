module;

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

export module converge.bridge.base64;

export namespace converge::bridge {

// Minimal base64 decode for passing binary payloads (documents) through JSON.
// Returns nullopt on invalid input.
std::optional<std::vector<std::uint8_t>> base64_decode(const std::string& b64);

} // namespace converge::bridge
