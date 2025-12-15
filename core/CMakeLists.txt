cmake_minimum_required(VERSION 3.25)

project(omnisync_core VERSION 0.1.0 LANGUAGES CXX)

option(OMNISYNC_WITH_ONNXRUNTIME "Enable ONNX Runtime integration" OFF)
option(OMNISYNC_WITH_LLAMA "Enable llama.cpp integration" OFF)
option(OMNISYNC_WITH_CPR "Enable cpr HTTP client" OFF)
option(OMNISYNC_WITH_PUGIXML "Enable pugixml RSS parsing" OFF)

add_library(omnisync_core STATIC)

target_compile_features(omnisync_core PUBLIC cxx_std_20)

target_include_directories(omnisync_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_sources(omnisync_core
  PRIVATE
    src/core_api.cpp
    src/graph/dag_engine.cpp
    src/graph/dag_registry.cpp
    src/graph/nodes/node_social_sync.cpp
    src/graph/nodes/node_financial_audit.cpp
    src/graph/nodes/node_schedule_parse.cpp
    src/graph/nodes/node_news_fetch.cpp

    src/ml/onnx_wrapper.cpp
    src/ml/llm_bridge.cpp

    src/finance/plaid_client.cpp
    src/finance/credit_monitor_placeholder.cpp

    src/ingestion/pdf_extractor.cpp
    src/ingestion/sheet_parser.cpp

    src/news/rss_fetcher.cpp
    src/news/rss_parser.cpp

    src/social/social_manager.cpp
)

target_compile_definitions(omnisync_core
  PUBLIC
    $<$<BOOL:${OMNISYNC_WITH_ONNXRUNTIME}>:OMNISYNC_WITH_ONNXRUNTIME=1>
    $<$<BOOL:${OMNISYNC_WITH_LLAMA}>:OMNISYNC_WITH_LLAMA=1>
    $<$<BOOL:${OMNISYNC_WITH_CPR}>:OMNISYNC_WITH_CPR=1>
    $<$<BOOL:${OMNISYNC_WITH_PUGIXML}>:OMNISYNC_WITH_PUGIXML=1>
)

# Dependency wiring is intentionally stubbed in this scaffold.
# Add find_package / add_subdirectory blocks here when you vendor deps.
