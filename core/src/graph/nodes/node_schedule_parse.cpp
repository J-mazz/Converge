#include "omnisync/graph/dag_registry.h"

#include "omnisync/ingestion/ingestion.h"

#include <string>

namespace omnisync::graph {

class ScheduleParseNode final : public GraphNode {
public:
  std::string name() const override { return "ScheduleParseNode"; }

  void execute(omnisync::Context& ctx) override {
    // Scaffold: parsing happens via ingestion module.
    ingestion::PdfExtractor pdf;
    ingestion::SheetParser sheet;

    (void)pdf;
    (void)sheet;

    ctx.response_text =
        "Schedule parsing (scaffold): wire PDFium/OpenXLSX to extract dates and tasks.";
  }
};

OMNISYNC_REGISTER_NODE("schedule_parse", ScheduleParseNode)

} // namespace omnisync::graph
