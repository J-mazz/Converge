#pragma once

#if CONVERGE_USE_MODULES
import converge.ingestion.models;
#else

#include <cstdint>
#include <string>
#include <vector>

namespace converge::ingestion {

// NOTE: This is Phase 4 scaffolding.
// - Parsers are designed to be DI-friendly and mockable.
// - Heavy parsing (PDF/XLSX) is intentionally isolated behind interfaces.
// - No exceptions should cross module boundaries; prefer empty outputs + error flags.

enum class EventType : std::uint8_t {
  MEETING = 0,
  TASK = 1,
  BILL_PAYMENT = 2,
  REMINDER = 3,
};

struct CalendarEntry {
  std::string title;
  std::string description;

  // Unix epoch seconds. Use 0 when unknown/ambiguous.
  std::int64_t start_time_epoch = 0;
  std::int64_t end_time_epoch = 0;

  EventType type = EventType::REMINDER;

  // Provenance
  std::string source_file; // e.g. "Syllabus_Fall2025.pdf"

  // Heuristic confidence: [0,1]
  // - Regex matches: high (e.g. 0.9)
  // - LLM inferences: variable (e.g. 0.4..0.8)
  float confidence_score = 0.0f;

  // Optional: parsed currency amount in cents (e.g. bill payments).
  std::int64_t amount_cents = 0;
};

struct DocumentRaw {
  std::string filename;
  std::vector<std::uint8_t> data;

  // Best-effort; may be detected from magic bytes if missing.
  std::string mime_type;
};

} // namespace converge::ingestion

#endif
