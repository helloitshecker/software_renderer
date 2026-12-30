cmake_minimum_required(VERSION 3.16)

find_package(SDL3 CONFIG REQUIRED)
find_package(Freetype REQUIRED)

add_library(SRLib STATIC
    Core/Image.cpp
    Core/Image.hpp
    Core/IO.hpp
    Core/Math.hpp
    Core/Time.hpp
    Core/Types.hpp

    Importer/Mesh.hpp

    Renderer/Buffer.hpp
    Renderer/Camera.hpp
    Renderer/Font.cpp
    Renderer/Font.hpp
    Renderer/Renderer.cpp
    Renderer/Renderer.hpp
    Renderer/Sampler.hpp
    Renderer/Texture.hpp

    Window/Events.cpp
    Window/Events.hpp
    Window/KeyCodes.hpp
    Window/Surface.cpp
    Window/Surface.hpp
    Window/Window.cpp
    Window/Window.hpp
)

target_link_libraries(SRLib PUBLIC SDL3::SDL3 Freetype::Freetype)

include(GNUInstallDirs)
install(TARGETS SRLib
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)


