cmake_minimum_required(VERSION 3.16)

project(software_renderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(Freetype REQUIRED)

include_directories(${CMAKE_SOURCE_DIR})

add_executable(software_renderer
    main.cpp
    Window.cpp
    Window.hpp
    Types.hpp
    Surface.hpp
    Surface.cpp
    Renderer.hpp
    Renderer.cpp
    Math.hpp
    Font.hpp
    Font.cpp
    Time.hpp
    Camera.hpp
    Events.hpp
    Events.cpp
    KeyCodes.hpp
    Image.hpp
    Image.cpp
    Texture.hpp
    Sampler.hpp
)

include(GNUInstallDirs)
install(TARGETS software_renderer
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)


target_link_libraries(software_renderer PRIVATE SDL3::SDL3 Freetype::Freetype)

add_custom_target(run
    COMMAND software_renderer
    DEPENDS software_renderer
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)
