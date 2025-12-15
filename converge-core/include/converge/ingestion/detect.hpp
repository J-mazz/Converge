#pragma once

#if CONVERGE_USE_MODULES
import converge.ingestion.detect;
#else

#include <cstdint>
#include <string>
#include <vector>

namespace converge::ingestion {

// Detect MIME type from magic bytes.
// This is intentionally conservative: unknown defaults to text/plain.
std::string detect_mime_type(const std::vector<std::uint8_t>& data);

} // namespace converge::ingestion

#endif
