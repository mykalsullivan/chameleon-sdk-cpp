cmake_minimum_required(VERSION 3.30)
project(ChameleonGameSDK LANGUAGES C CXX)

# --- Actual header library ---
add_library(ChameleonGameSDK INTERFACE)
target_include_directories(ChameleonGameSDK
    INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/internal/thirdparty>
)

# --- Dummy object used to enable IDE code analysis if not present ---
add_library(ChameleonGameSDK_dummy OBJECT)
target_sources(ChameleonGameSDK_dummy
    PRIVATE internal/src/dummy.cpp
)