module;

#include <cstdint>
#include <string>
#include <vector>

export module converge.ingestion.detect;

export namespace converge::ingestion {

// Detect MIME type from magic bytes.
// This is intentionally conservative: unknown defaults to text/plain.
std::string detect_mime_type(const std::vector<std::uint8_t>& data);

} // namespace converge::ingestion
