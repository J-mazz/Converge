#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#if CONVERGE_USE_MODULES
import converge.ingestion.detect;
#else
#include "converge/ingestion/detect.hpp"
#endif

namespace converge::ingestion {

TEST(DetectMimeType, DetectsPdfByMagicBytes) {
  const std::vector<std::uint8_t> pdf = {0x25, 0x50, 0x44, 0x46, 0x2D}; // %PDF-
  EXPECT_EQ(detect_mime_type(pdf), "application/pdf");
}

TEST(DetectMimeType, DetectsZipAsSpreadsheet) {
  const std::vector<std::uint8_t> zip = {0x50, 0x4B, 0x03, 0x04, 0x14, 0x00};
  EXPECT_EQ(detect_mime_type(zip),
            "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");
}

TEST(DetectMimeType, DefaultsToTextPlain) {
  const std::vector<std::uint8_t> t = {'h', 'e', 'l', 'l', 'o'};
  EXPECT_EQ(detect_mime_type(t), "text/plain");
}

} // namespace converge::ingestion
