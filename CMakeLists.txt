cmake_minimum_required(VERSION 3.24)

project(qt_editor_bridge VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.6 REQUIRED COMPONENTS Core Gui Widgets Network OpenGL OpenGLWidgets)

option(QT_EDITOR_ENABLE_VULKAN "Enable Vulkan backend scaffold" OFF)

qt_standard_project_setup()

set(QT_EDITOR_SOURCES
    src/main.cpp
    src/app/AppConfig.cpp
    src/bridge/BridgeServer.cpp
    src/bridge/JsonProtocol.cpp
    src/core/DocumentModel.cpp
    src/render/RenderBackend.cpp
    src/render/GpuSceneWidget.cpp
    src/ui/MainWindow.cpp
)

set(QT_EDITOR_HEADERS
    src/app/AppConfig.hpp
    src/bridge/BridgeServer.hpp
    src/bridge/JsonProtocol.hpp
    src/core/DocumentModel.hpp
    src/render/RenderBackend.hpp
    src/render/GpuSceneWidget.hpp
    src/ui/MainWindow.hpp
)

add_executable(qt_editor_bridge WIN32
    ${QT_EDITOR_SOURCES}
    ${QT_EDITOR_HEADERS}
)

target_include_directories(qt_editor_bridge PRIVATE src)
target_link_libraries(qt_editor_bridge PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network Qt6::OpenGL Qt6::OpenGLWidgets)

if(QT_EDITOR_ENABLE_VULKAN)
    find_package(Vulkan REQUIRED)
    target_compile_definitions(qt_editor_bridge PRIVATE QT_EDITOR_ENABLE_VULKAN=1)
    target_link_libraries(qt_editor_bridge PRIVATE Vulkan::Vulkan)
    target_sources(qt_editor_bridge PRIVATE
        src/render/VulkanBackend.cpp
        src/render/VulkanBackend.hpp
    )
endif()

if(MSVC)
    target_compile_options(qt_editor_bridge PRIVATE /W4 /permissive-)
else()
    target_compile_options(qt_editor_bridge PRIVATE -Wall -Wextra -Wpedantic)
endif()
