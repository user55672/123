cmake_minimum_required(VERSION 3.15)

project(samp-plugin)

set(PSDK_EXAMPLES OFF)
set(PSDK_INSTALL OFF)
set(PSDK_GTASA ON)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)

FetchContent_Declare(
    kthook
    GIT_REPOSITORY https://github.com/kin4stat/kthook.git
    GIT_TAG 4331456543f408c42122ced22144cfb698031266
)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG 691b89baae95d56df42a59b031c9d19685b7ab2f
)

FetchContent_Declare(
    rakhook
    GIT_REPOSITORY https://github.com/aclrtx/SAMP-RakHook.git
    GIT_TAG 977edad265ddc44c27ea4c032474987a29730575
)

FetchContent_Declare(
    sampapi
    GIT_REPOSITORY https://github.com/BlastHackNet/SAMP-API.git
    GIT_TAG 6d4db99ab41f19d1a6a7c6cd48f5878bd1e14b62
)

FetchContent_Declare(
    plugin-sdk
    GIT_REPOSITORY https://github.com/imring/plugin-sdk.git
    GIT_TAG 81b18b744b64db3058f48344c144591c9030205b
)

FetchContent_MakeAvailable(
    kthook

    imgui

    rakhook
    sampapi
    plugin-sdk
)

file(GLOB ${PROJECT_NAME}_IMGUI_LIST ${imgui_SOURCE_DIR}/*.cpp)
list(APPEND ${PROJECT_NAME}_IMGUI_LIST ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp)
list(APPEND ${PROJECT_NAME}_IMGUI_LIST ${imgui_SOURCE_DIR}/backends/imgui_impl_dx9.cpp)

file(GLOB_RECURSE ${PROJECT_NAME}_LIST source/*.cpp)

add_library(${PROJECT_NAME} SHARED
    ${${PROJECT_NAME}_LIST}

    ${${PROJECT_NAME}_IMGUI_LIST}
)

if (NOT "${DXSDK_DIR}" STREQUAL "")
    target_include_directories(${PROJECT_NAME} PUBLIC ${DXSDK_DIR}/Include)
    target_link_directories(${PROJECT_NAME} PUBLIC ${DXSDK_DIR}/Lib/x86)
elseif (NOT "$ENV{DXSDK_DIR}" STREQUAL "")
    target_include_directories(${PROJECT_NAME} PUBLIC $ENV{DXSDK_DIR}/Include)
    target_link_directories(${PROJECT_NAME} PUBLIC $ENV{DXSDK_DIR}/Lib/x86)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE
    source

    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    kthook

    rakhook
    sampapi
    pluginsdk::gtasa

    d3d9
    d3dx9
)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)

set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".asi")