cmake_minimum_required(VERSION 3.16)

project(RealtimeRenderingEngine LANGUAGES CXX C)

set(CMAKE_AUTOMOC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGL OpenGLWidgets)

include_directories(
    src
    external
    external/glew/include
)

add_executable(${PROJECT_NAME} WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/settings.h src/settings.cpp

    src/ui/mainwindow.h src/ui/mainwindow.cpp
    src/ui/aspectratiowidget.hpp

    src/rendering/realtime.h src/rendering/realtime.cpp
    src/rendering/camera.h src/rendering/camera.cpp
    src/rendering/shaderloader.h
    src/rendering/shadersetter.h src/rendering/shadersetter.cpp
    src/rendering/meshrenderer.h src/rendering/meshrenderer.cpp
    src/rendering/shapemesh.h src/rendering/shapemesh.cpp
    src/rendering/instancing.h src/rendering/instancing.cpp
    src/rendering/shapes/shapes.h src/rendering/shapes/shapes.cpp
    src/rendering/shapes/Cone.h src/rendering/shapes/Cone.cpp
    src/rendering/shapes/Cube.h src/rendering/shapes/Cube.cpp
    src/rendering/shapes/Cylinder.h src/rendering/shapes/Cylinder.cpp
    src/rendering/shapes/Sphere.h src/rendering/shapes/Sphere.cpp

    src/postprocessing/postprocessing.h src/postprocessing/postprocessing.cpp
    src/postprocessing/ascii.h src/postprocessing/ascii.cpp
    src/postprocessing/bloom.h src/postprocessing/bloom.cpp

    src/plants/lsystemgenerator.h src/plants/lsystemgenerator.cpp
    src/plants/lsystemmesher.h src/plants/lsystemmesher.cpp
    src/plants/lsystemoperation.h src/plants/lsystemoperation.cpp
    src/plants/lsystempreset.h src/plants/lsystempreset.cpp
    src/plants/lsystems.h src/plants/lsystems.cpp
    src/plants/plantrenderer.h src/plants/plantrenderer.cpp
    src/plants/turtle.h src/plants/turtle.cpp

    src/particles/particle.h src/particles/particle.cpp

    src/utils/scenedata.h
    src/utils/scenefilereader.h src/utils/scenefilereader.cpp
    src/utils/sceneparser.h src/utils/sceneparser.cpp
    src/utils/meshloader.h src/utils/meshloader.cpp
    src/utils/resourcepaths.h src/utils/resourcepaths.cpp
)

# Fallback location of scenefiles/ when the app is not running from a bundle
target_compile_definitions(${PROJECT_NAME} PRIVATE PROJECT_ROOT="${CMAKE_SOURCE_DIR}")

add_library(StaticGLEW STATIC external/glew/src/glew.c)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt::Core
    Qt::Gui
    Qt::Widgets
    Qt::OpenGL
    Qt::OpenGLWidgets
    StaticGLEW
)

qt6_add_resources(${PROJECT_NAME} "Resources"
    PREFIX
        "/"
    FILES
        shaders/default.frag
        shaders/default.vert
        shaders/particle.frag
        shaders/particle.vert
        shaders/phong_instanced.vert
        shaders/passthrough.frag
        shaders/texture.vert
        shaders/ascii.frag
        shaders/brightpass.frag
        shaders/blur.frag
        shaders/bloomcombine.frag
        shaders/tonemap.frag
        textures/ascii_atlas.png
)

# macOS: build a .app and keep the sample scenes and meshes inside it
if (APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE_BUNDLE_NAME "Realtime Rendering Engine"
        MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.realtime-rendering-engine"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
        MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_SOURCE_DIR}/cmake/Info.plist.in"
    )
    add_custom_target(bundle_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/scenefiles"
                "$<TARGET_BUNDLE_CONTENT_DIR:${PROJECT_NAME}>/Resources/scenefiles"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/meshes"
                "$<TARGET_BUNDLE_CONTENT_DIR:${PROJECT_NAME}>/Resources/meshes"
        COMMENT "Copying sample scenes and meshes into the app bundle"
    )
    add_dependencies(bundle_assets ${PROJECT_NAME})
endif()

if (WIN32)
  add_compile_definitions(GLEW_STATIC)
  target_link_libraries(${PROJECT_NAME} PRIVATE
    opengl32
    glu32
  )
endif()

if (MSVC)
  target_compile_definitions(${PROJECT_NAME} PRIVATE _USE_MATH_DEFINES NOMINMAX TINYOBJLOADER_DISABLE_FAST_FLOAT)
  target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
elseif (MSYS OR MINGW)
  set(CMAKE_CXX_FLAGS "-Wno-volatile")
endif()
if (APPLE)
  set(CMAKE_CXX_FLAGS "-Wno-deprecated-volatile")
endif()
