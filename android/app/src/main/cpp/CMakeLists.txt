cmake_minimum_required(VERSION 3.22.1)

project(converge_jni LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ensure static libraries we link into our shared library are built as PIC.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ---- Converge core (C++20) ----
set(CONVERGE_CORE_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../../../converge-core")

# Disable tests and network-fetched dependencies for Android builds.
set(CONVERGE_GRAPH_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CONVERGE_FINANCE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CONVERGE_FEED_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CONVERGE_INGEST_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CONVERGE_BRIDGE_BUILD_TESTS OFF CACHE BOOL "" FORCE)

# Avoid FetchContent downloads during Gradle builds.
set(CONVERGE_BRIDGE_WITH_NLOHMANN OFF CACHE BOOL "" FORCE)
set(CONVERGE_FEED_WITH_PUGIXML OFF CACHE BOOL "" FORCE)
set(CONVERGE_NETWORK_WITH_CPR OFF CACHE BOOL "" FORCE)

add_subdirectory("${CONVERGE_CORE_DIR}" "${CMAKE_BINARY_DIR}/converge-core-build")

# ---- JNI shared library ----
add_library(converge_jni SHARED
    native-lib.cpp
)

target_link_libraries(converge_jni
    PRIVATE
      converge_bridge_core
)

# Android system libraries
find_library(log-lib log)
find_library(android-lib android)

if (log-lib)
  target_link_libraries(converge_jni PRIVATE ${log-lib})
endif()

if (android-lib)
  target_link_libraries(converge_jni PRIVATE ${android-lib})
endif()

# Keep symbol names stable for System.loadLibrary("converge_jni")
set_target_properties(converge_jni PROPERTIES OUTPUT_NAME "converge_jni")
