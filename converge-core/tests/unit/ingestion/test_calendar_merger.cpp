#include <gtest/gtest.h>

#if CONVERGE_USE_MODULES
import converge.ingestion.calendar_merger;
import converge.ingestion.models;
#else
#include "converge/ingestion/calendar_merger.hpp"
#endif

namespace converge::ingestion {

TEST(CalendarMerger, DeduplicatesByTitleTypeAndTime) {
  CalendarEntry a;
  a.title = "Pay Rent";
  a.type = EventType::BILL_PAYMENT;
  a.start_time_epoch = 1735603200; // arbitrary

  CalendarEntry dup = a;
  dup.confidence_score = 0.1f;

  CalendarEntry b;
  b.title = "Pay Rent";
  b.type = EventType::BILL_PAYMENT;
  b.start_time_epoch = a.start_time_epoch + 30; // within tolerance

  CalendarEntry c;
  c.title = "Pay Rent";
  c.type = EventType::BILL_PAYMENT;
  c.start_time_epoch = a.start_time_epoch + 5000; // outside tolerance

  auto merged = CalendarMerger::merge({a}, {dup, b, c}, 60);
  ASSERT_EQ(merged.size(), 2u);
}

TEST(CalendarMerger, TreatsUnknownStartTimeAsDuplicate) {
  CalendarEntry a;
  a.title = "Review";
  a.type = EventType::REMINDER;
  a.start_time_epoch = 0;

  CalendarEntry b = a;

  auto merged = CalendarMerger::merge({a}, {b});
  ASSERT_EQ(merged.size(), 1u);
}

} // namespace converge::ingestion
