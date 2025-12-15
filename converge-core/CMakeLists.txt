cmake_minimum_required(VERSION 3.25)

project(converge_graph_engine VERSION 0.1.0 LANGUAGES CXX)

option(CONVERGE_GRAPH_BUILD_TESTS "Build converge graph unit tests" ON)
option(CONVERGE_FINANCE_BUILD_TESTS "Build converge finance unit tests" ON)
option(CONVERGE_FEED_BUILD_TESTS "Build converge feed unit tests" ON)
option(CONVERGE_INGEST_BUILD_TESTS "Build converge ingestion unit tests" ON)
option(CONVERGE_BRIDGE_BUILD_TESTS "Build converge bridge unit tests" ON)
option(CONVERGE_FEED_WITH_PUGIXML "Enable pugixml-based RSS/Atom parsing" ON)
option(CONVERGE_BRIDGE_WITH_NLOHMANN "Enable nlohmann/json for bridge action parsing and state snapshots" ON)
option(CONVERGE_NETWORK_WITH_CPR "Enable libcpr-backed real HTTP client (Phase 6)" ON)
option(CONVERGE_USE_MODULES "Enable experimental C++20 modules (host-only; not supported on Android NDK CMake)" OFF)

# ---- C++20 Modules (experimental) ----
# We only enable actual module compilation when:
# - caller opts in (CONVERGE_USE_MODULES)
# - CMake is new enough to support module dependency scanning reliably
# - compiler+generator combo is known to work (today: Clang + Ninja)
#
# Android's NDK CMake (3.22.x) does not support this path, so it automatically
# falls back to headers via the transitional headers in include/.

set(CONVERGE_ENABLE_COMPILED_MODULES OFF)

if (CONVERGE_USE_MODULES)
  if (ANDROID OR CMAKE_SYSTEM_NAME STREQUAL "Android")
    message(STATUS "CONVERGE_USE_MODULES=ON but Android/NDK toolchains do not reliably support compiled C++20 modules; falling back to headers-only mode.")
  elseif (CMAKE_VERSION VERSION_LESS "3.28")
    message(STATUS "CONVERGE_USE_MODULES=ON but CMake ${CMAKE_VERSION} < 3.28; falling back to headers-only mode.")
  elseif (NOT (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang"))
    message(STATUS "CONVERGE_USE_MODULES=ON but compiler is '${CMAKE_CXX_COMPILER_ID}'; compiled modules are currently supported with Clang. Falling back to headers-only mode.")
  elseif (NOT CMAKE_GENERATOR MATCHES "Ninja")
    message(STATUS "CONVERGE_USE_MODULES=ON but generator is '${CMAKE_GENERATOR}'; compiled modules are currently supported with Ninja. Falling back to headers-only mode.")
  else()
    set(CONVERGE_ENABLE_COMPILED_MODULES ON)
    # Enable dependency scanning unless the user has explicitly set it.
    if (NOT DEFINED CMAKE_CXX_SCAN_FOR_MODULES)
      set(CMAKE_CXX_SCAN_FOR_MODULES ON CACHE BOOL "Enable C++ module dependency scanning" FORCE)
    endif()
  endif()
endif()

if (CONVERGE_ENABLE_COMPILED_MODULES)
  add_library(converge_modules STATIC)
  target_compile_features(converge_modules PUBLIC cxx_std_20)
  target_compile_definitions(converge_modules PUBLIC CONVERGE_USE_MODULES=1)

  target_sources(converge_modules
    PUBLIC
      FILE_SET CXX_MODULES FILES
        modules/converge.types.ixx
        modules/converge.infrastructure.ixx
        modules/converge.common.result.ixx
        modules/converge.graph.context.ixx
        modules/converge.graph.inode.ixx
        modules/converge.graph.imodel.ixx
        modules/converge.graph.graph_engine.ixx
        modules/converge.graph.model_factory.ixx
        modules/converge.nodes.core_nodes.ixx
        modules/converge.nodes.domain_nodes.ixx
        modules/converge.nodes.ingestion_nodes.ixx
        modules/converge.finance.models.ixx
        modules/converge.finance.http.ixx
        modules/converge.finance.http_factory.ixx
        modules/converge.finance.token_store.ixx
        modules/converge.finance.credit_monitor.ixx
        modules/converge.finance.financial_manager.ixx
        modules/converge.security.ivault.ixx
        modules/converge.security.secure_wipe.ixx
        modules/converge.ingestion.models.ixx
        modules/converge.ingestion.iparser.ixx
        modules/converge.ingestion.detect.ixx
        modules/converge.ingestion.json.ixx
        modules/converge.ingestion.date_utils.ixx
        modules/converge.ingestion.calendar_merger.ixx
        modules/converge.ingestion.ingestion_factory.ixx
        modules/converge.news.string_utils.ixx
        modules/converge.news.models.ixx
        modules/converge.news.rss_parser.ixx
        modules/converge.news.news_aggregator.ixx
        modules/converge.social.social_manager.ixx
        modules/converge.bridge.base64.ixx
        modules/converge.bridge.app_controller.ixx
  )

  # Transitional headers still live under include/ and are used by non-module builds.
  target_include_directories(converge_modules PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
else()
  add_library(converge_modules INTERFACE)
  target_compile_definitions(converge_modules INTERFACE CONVERGE_USE_MODULES=0)
endif()

# ---- Dependency: CPR (HTTP Client) ----
# Keep this near the top so converge_finance_core can link it.
if (CONVERGE_NETWORK_WITH_CPR)
  include(FetchContent)
  FetchContent_Declare(
    cpr
    URL https://github.com/libcpr/cpr/archive/refs/tags/1.14.1.zip
  )

  # CPR options to keep build light/compatible.
  set(CPR_USE_SYSTEM_CURL OFF CACHE BOOL "" FORCE)
  set(CPR_BUILD_TESTS OFF CACHE BOOL "" FORCE)
  set(CPR_FORCE_USE_SYSTEM_CURL OFF CACHE BOOL "" FORCE)
  # CPR 1.14.x defaults to building curl with libpsl enabled; that path can
  # require meson in some environments. Keep our build dependency-free.
  set(CPR_CURL_USE_LIBPSL OFF CACHE BOOL "" FORCE)

  FetchContent_MakeAvailable(cpr)
endif()

add_library(converge_graph STATIC)

target_compile_features(converge_graph PUBLIC cxx_std_20)

target_link_libraries(converge_graph PUBLIC converge_modules)

target_include_directories(converge_graph
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_sources(converge_graph
  PRIVATE
    # NOTE: C++20 modules are currently optional/experimental in this repo.
    # We keep the interface units in-tree but do not compile them by default.
    # When enabling CONVERGE_USE_MODULES, you must use a toolchain/CMake combo
    # that supports C++20 module dependency scanning.
    src/routing/onnx_backend_stub.cpp
    src/routing/router_model_stub.cpp
    src/graph/graph_engine.cpp

    src/nodes/core/node_entry_router.cpp
    src/nodes/core/node_global_error.cpp
    src/nodes/core/node_recovery_strategy.cpp

    src/nodes/finance/node_finance_sync.cpp

    src/nodes/ingestion/node_ingest_doc.cpp
    src/nodes/ingestion/node_analyze_text.cpp
    src/nodes/ingestion/node_review_events.cpp

    src/nodes/news/node_news_fetch.cpp
    src/nodes/social/node_social_sync.cpp
)

# ================================
# Phase 2: converge-finance-core
# ================================

add_library(converge_finance_core STATIC)

target_compile_features(converge_finance_core PUBLIC cxx_std_20)

target_link_libraries(converge_finance_core PUBLIC converge_modules)

target_include_directories(converge_finance_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_sources(converge_finance_core
  PRIVATE
    src/security/secure_wipe.cpp
    src/finance/token_store.cpp
    src/providers/plaid_client.cpp

    # Phase 6: Networking & Real Data
    src/finance/http_factory.cpp
)

if (CONVERGE_NETWORK_WITH_CPR)
  target_sources(converge_finance_core PRIVATE src/finance/cpr_http_client.cpp)
  if (TARGET cpr::cpr)
    target_link_libraries(converge_finance_core PRIVATE cpr::cpr)
  endif()
  target_compile_definitions(converge_finance_core PUBLIC CONVERGE_NETWORK_WITH_CPR=1)
else()
  target_compile_definitions(converge_finance_core PUBLIC CONVERGE_NETWORK_WITH_CPR=0)
endif()

target_link_libraries(converge_graph PUBLIC converge_finance_core)

# ================================
# Phase 3: converge-feed-core
# ================================

add_library(converge_feed_core STATIC)

target_compile_features(converge_feed_core PUBLIC cxx_std_20)

target_link_libraries(converge_feed_core PUBLIC converge_modules)

target_include_directories(converge_feed_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_sources(converge_feed_core
  PRIVATE
    src/feed/news/news_aggregator.cpp
    src/feed/news/string_utils.cpp
    src/feed/news/parsers/rss_parser.cpp
    src/feed/social/social_manager.cpp
)

target_compile_definitions(converge_feed_core
  PRIVATE
    $<$<BOOL:${CONVERGE_FEED_WITH_PUGIXML}>:CONVERGE_FEED_WITH_PUGIXML=1>
)

target_link_libraries(converge_graph PUBLIC converge_feed_core)

# ================================
# Phase 4: converge-ingest-core
# ================================

add_library(converge_ingest_core STATIC)

target_compile_features(converge_ingest_core PUBLIC cxx_std_20)

target_link_libraries(converge_ingest_core PUBLIC converge_modules)

target_include_directories(converge_ingest_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_sources(converge_ingest_core
  PRIVATE
    src/ingestion/detect.cpp
    src/ingestion/date_utils.cpp
    src/ingestion/json.cpp
    src/ingestion/ingestion_factory.cpp

    src/ingestion/calendar/calendar_merger.cpp

    src/ingestion/parsers/text/plain_text_parser.cpp
    src/ingestion/parsers/sheet/csv_parser.cpp
    src/ingestion/parsers/sheet/xlsx_parser.cpp
    src/ingestion/parsers/pdf/pdf_parser.cpp
)

target_link_libraries(converge_graph PUBLIC converge_ingest_core)

if (CONVERGE_GRAPH_BUILD_TESTS OR CONVERGE_FINANCE_BUILD_TESTS OR CONVERGE_FEED_BUILD_TESTS OR CONVERGE_INGEST_BUILD_TESTS OR CONVERGE_BRIDGE_BUILD_TESTS OR CONVERGE_BRIDGE_WITH_NLOHMANN)
  include(CTest)
  enable_testing()

  include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
  )
  set(gtest_force_shared_crt OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)

  if (CONVERGE_BRIDGE_WITH_NLOHMANN)
    FetchContent_Declare(
      nlohmann_json
      URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
    )
    FetchContent_MakeAvailable(nlohmann_json)
  endif()

  if (CONVERGE_FEED_WITH_PUGIXML)
    FetchContent_Declare(
      pugixml
      URL https://github.com/zeux/pugixml/archive/refs/tags/v1.15.zip
    )
    FetchContent_MakeAvailable(pugixml)

    if (TARGET pugixml::pugixml)
      target_link_libraries(converge_feed_core PRIVATE pugixml::pugixml)
    elseif (TARGET pugixml)
      target_link_libraries(converge_feed_core PRIVATE pugixml)
    endif()
  endif()

endif()

# ================================
# Phase 5: converge-bridge-core
# ================================

add_library(converge_bridge_core STATIC)

target_compile_features(converge_bridge_core PUBLIC cxx_std_20)

target_link_libraries(converge_bridge_core PUBLIC converge_modules)

target_include_directories(converge_bridge_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_sources(converge_bridge_core
  PRIVATE
    src/bridge/app_controller.cpp
    src/bridge/base64.cpp
    src/bridge/c_api.cpp
)

target_link_libraries(converge_bridge_core PUBLIC converge_graph)

if (CONVERGE_BRIDGE_WITH_NLOHMANN)
  if (TARGET nlohmann_json::nlohmann_json)
    target_link_libraries(converge_bridge_core PUBLIC nlohmann_json::nlohmann_json)
  endif()
  target_compile_definitions(converge_bridge_core PUBLIC CONVERGE_BRIDGE_WITH_NLOHMANN=1)
else()
  target_compile_definitions(converge_bridge_core PUBLIC CONVERGE_BRIDGE_WITH_NLOHMANN=0)
endif()

if (CONVERGE_GRAPH_BUILD_TESTS)

  add_executable(converge_graph_tests
    tests/unit/test_graph_engine.cpp
    tests/unit/test_context.cpp
  )

  target_compile_features(converge_graph_tests PRIVATE cxx_std_20)
  target_link_libraries(converge_graph_tests PRIVATE converge_graph GTest::gtest_main)

  include(GoogleTest)
  gtest_discover_tests(converge_graph_tests)
endif()

if (CONVERGE_FINANCE_BUILD_TESTS)
  add_executable(converge_finance_core_tests
    tests/unit/finance/test_financial_manager.cpp
    tests/unit/finance/test_credit_monitor.cpp
  )

  target_compile_features(converge_finance_core_tests PRIVATE cxx_std_20)
  target_link_libraries(converge_finance_core_tests PRIVATE converge_finance_core GTest::gtest_main)

  include(GoogleTest)
  gtest_discover_tests(converge_finance_core_tests)
endif()

if (CONVERGE_FEED_BUILD_TESTS)
  add_executable(converge_feed_core_tests
    tests/unit/feed/test_rss_parser.cpp
    tests/unit/feed/test_social_manager.cpp
  )

  target_compile_features(converge_feed_core_tests PRIVATE cxx_std_20)
  target_link_libraries(converge_feed_core_tests PRIVATE converge_feed_core GTest::gtest_main)

  target_compile_definitions(converge_feed_core_tests
    PRIVATE
      CONVERGE_TEST_FEED_ASSETS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/unit/feed"
  )

  include(GoogleTest)
  gtest_discover_tests(converge_feed_core_tests)
endif()

if (CONVERGE_INGEST_BUILD_TESTS)
  add_executable(converge_ingest_core_tests
    tests/unit/ingestion/test_detect.cpp
    tests/unit/ingestion/test_plain_text_parser.cpp
    tests/unit/ingestion/test_calendar_merger.cpp
    tests/unit/ingestion/test_nodes_ingestion_flow.cpp
  )

  target_compile_features(converge_ingest_core_tests PRIVATE cxx_std_20)
  target_link_libraries(converge_ingest_core_tests PRIVATE converge_graph GTest::gtest_main)

  include(GoogleTest)
  gtest_discover_tests(converge_ingest_core_tests)
endif()

if (CONVERGE_BRIDGE_BUILD_TESTS)
  add_executable(converge_bridge_core_tests
    tests/unit/bridge/test_app_controller.cpp
  )

  target_compile_features(converge_bridge_core_tests PRIVATE cxx_std_20)
  target_link_libraries(converge_bridge_core_tests PRIVATE converge_bridge_core GTest::gtest_main)

  include(GoogleTest)
  gtest_discover_tests(converge_bridge_core_tests)
endif()
