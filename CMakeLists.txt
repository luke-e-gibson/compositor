cmake_minimum_required(VERSION 3.16)
project(compositor CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)

find_package(PkgConfig REQUIRED)
pkg_check_modules(WLROOTS REQUIRED IMPORTED_TARGET wlroots-0.20)
pkg_check_modules(WAYLAND_SERVER REQUIRED IMPORTED_TARGET wayland-server)
pkg_check_modules(XKBCOMMON REQUIRED IMPORTED_TARGET xkbcommon)
pkg_check_modules(WAYLAND_PROTOCOLS REQUIRED wayland-protocols)
pkg_check_modules(XCB REQUIRED IMPORTED_TARGET xcb)

# Generate the xdg-shell header tinywl needs
pkg_get_variable(WAYLAND_PROTOCOLS_DIR wayland-protocols pkgdatadir)
add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/xdg-shell-protocol.h
    COMMAND wayland-scanner server-header
            ${WAYLAND_PROTOCOLS_DIR}/stable/xdg-shell/xdg-shell.xml
            ${CMAKE_BINARY_DIR}/xdg-shell-protocol.h
    DEPENDS ${WAYLAND_PROTOCOLS_DIR}/stable/xdg-shell/xdg-shell.xml
)
add_custom_target(xdg_shell_header DEPENDS ${CMAKE_BINARY_DIR}/xdg-shell-protocol.h)

add_executable(compositor src/main.cpp)
add_dependencies(compositor xdg_shell_header)

set(LAYER_XML ${CMAKE_SOURCE_DIR}/protocols/wlr-layer-shell-unstable-v1.xml)
add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/wlr-layer-shell-unstable-v1-protocol.h
    COMMAND wayland-scanner server-header
            ${LAYER_XML}
            ${CMAKE_BINARY_DIR}/wlr-layer-shell-unstable-v1-protocol.h
    DEPENDS ${LAYER_XML}
)
add_custom_target(layer_shell_header
    DEPENDS ${CMAKE_BINARY_DIR}/wlr-layer-shell-unstable-v1-protocol.h)
add_dependencies(compositor layer_shell_header)

target_include_directories(compositor PRIVATE ${CMAKE_BINARY_DIR})
target_compile_definitions(compositor PRIVATE WLR_USE_UNSTABLE)
target_link_libraries(compositor PRIVATE
    PkgConfig::WLROOTS PkgConfig::WAYLAND_SERVER PkgConfig::XKBCOMMON
    PkgConfig::XCB)
