#include <gtest/gtest.h>

#include <string>
#include <vector>

#if CONVERGE_USE_MODULES
import converge.ingestion.ingestion_factory;
import converge.ingestion.iparser;
import converge.ingestion.models;
#else
#include "converge/ingestion/ingestion_factory.hpp"
#include "converge/ingestion/iparser.hpp"
#include "converge/ingestion/models.hpp"
#endif

namespace converge::ingestion {

TEST(PlainTextParser, ExtractsDueDateAndAmount) {
  DocumentRaw doc;
  doc.filename = "sample.txt";
  const std::string content = "Invoice\nDue: 2025-12-31\nAlso Due: $500.00\n";
  doc.data.assign(content.begin(), content.end());
  doc.mime_type = "text/plain";

  auto parser = IngestionFactory::get_parser(doc.mime_type);
  ASSERT_TRUE(parser);

  auto [text, entries] = parser->parse(doc);
  EXPECT_FALSE(text.empty());

  ASSERT_GE(entries.size(), 2u);

  bool saw_task = false;
  bool saw_payment = false;

  for (const auto& e : entries) {
    if (e.type == EventType::TASK) {
      saw_task = true;
      EXPECT_NE(e.start_time_epoch, 0);
      EXPECT_GE(e.confidence_score, 0.8f);
    }
    if (e.type == EventType::BILL_PAYMENT) {
      saw_payment = true;
      EXPECT_EQ(e.amount_cents, 50000);
    }
  }

  EXPECT_TRUE(saw_task);
  EXPECT_TRUE(saw_payment);
}

} // namespace converge::ingestion
