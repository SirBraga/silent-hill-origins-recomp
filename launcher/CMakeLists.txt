cmake_minimum_required(VERSION 3.20)
project(sho_launcher CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

# Reuse the sources the runtime build already downloaded, when present (saves a clone).
set(_deps "${CMAKE_CURRENT_LIST_DIR}/../tools/PS2Recomp/out/rt/_deps")
foreach(dep raylib imgui rlimgui)
    if(EXISTS "${_deps}/${dep}-src" AND NOT FETCHCONTENT_SOURCE_DIR_${dep})
        string(TOUPPER ${dep} up)
        set(FETCHCONTENT_SOURCE_DIR_${up} "${_deps}/${dep}-src" CACHE PATH "" FORCE)
    endif()
endforeach()

FetchContent_Declare(raylib GIT_REPOSITORY https://github.com/raysan5/raylib.git GIT_TAG 5.5 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(raylib)
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG v1.92.7-docking GIT_SHALLOW TRUE)
FetchContent_Declare(rlImGui GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git GIT_TAG Raylib_5_5 GIT_SHALLOW TRUE)
foreach(d imgui rlImGui)
    FetchContent_GetProperties(${d})
    string(TOLOWER ${d} dl)
    if(NOT ${dl}_POPULATED)
        FetchContent_Populate(${d})
    endif()
endforeach()

add_library(imgui_lib STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/third_party/rlImGui.cpp)
target_include_directories(imgui_lib PUBLIC ${imgui_SOURCE_DIR} ${rlimgui_SOURCE_DIR})
target_link_libraries(imgui_lib PUBLIC raylib)

add_executable(sho_launcher src/main.cpp src/launcher.cpp src/cd_overlay.cpp src/disc_elf.cpp src/i18n.cpp src/ui.cpp)
target_link_libraries(sho_launcher PRIVATE imgui_lib)

# Windows: the game's icon on the .exe and, through the GLFW_ICON resource name GLFW looks for, on the window.
if(WIN32)
    enable_language(RC)
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/sho_icon.rc "GLFW_ICON ICON \"${CMAKE_CURRENT_SOURCE_DIR}/assets/sho.ico\"\n")
    target_sources(sho_launcher PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/sho_icon.rc)
endif()

add_executable(cd_overlay_test EXCLUDE_FROM_ALL tests/cd_overlay_test.cpp src/cd_overlay.cpp)
add_executable(disc_elf_test EXCLUDE_FROM_ALL tests/disc_elf_test.cpp src/disc_elf.cpp)
add_executable(i18n_test EXCLUDE_FROM_ALL tests/i18n_test.cpp src/i18n.cpp)
target_compile_definitions(i18n_test PRIVATE LAUNCHER_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/src")
