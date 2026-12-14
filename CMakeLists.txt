cmake_minimum_required(VERSION 3.26)
project(CBGE-2D VERSION 0.1.0 LANGUAGES CXX)

include(FetchContent)
cmake_policy(SET CMP0135 NEW)

# Build the engine's dependencies here so every consumer gets one setup.
# Skip a dependency when the parent project has already created its target.
if(NOT TARGET sfml-graphics)
    option(SFML_BUILD_AUDIO "Build SFML audio" OFF)
    option(SFML_BUILD_NETWORK "Build SFML network" OFF)
    FetchContent_Declare(sfml
        URL https://github.com/SFML/SFML/archive/refs/tags/3.0.1.tar.gz
    )
    FetchContent_MakeAvailable(sfml)
endif()

if(NOT TARGET pugixml)
    FetchContent_Declare(pugixml
        URL https://github.com/zeux/pugixml/releases/download/v1.15/pugixml-1.15.tar.gz
    )
    FetchContent_MakeAvailable(pugixml)
endif()

if(NOT TARGET tgui)
    set(TGUI_BACKEND "SFML_GRAPHICS" CACHE STRING "TGUI backend" FORCE)
    set(TGUI_BUILD_GUI_BUILDER OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(TGUI
        URL https://github.com/texus/TGUI/archive/refs/tags/v1.12.1.tar.gz
    )
    FetchContent_MakeAvailable(TGUI)
endif()

# This target compiles only the reusable engine implementation.
add_library(CBGE-2D
    src/Animation/AnimatorGraph.cpp
    src/Animation/AnimatorTreeManager.cpp
    src/App.cpp
    src/AppContext.cpp
    src/Host/SfmlHost.cpp
    src/Collisions/CollisionsManager.cpp
    src/Components/Animator.cpp
    src/Components/Camera.cpp
    src/Components/CharacterController.cpp
    src/Components/Collider.cpp
    src/Components/Component.cpp
    src/Components/ComponentFactory.cpp
    src/Components/Renderer.cpp
    src/Components/UIDocument.cpp
    src/Input/InputAction.cpp
    src/Input/InputManager.cpp
    src/Parsing/ParserDispatcher.cpp
    src/Parsing/XMLParser.cpp
    src/Rendering/RenderManager.cpp
    src/Rendering/ResourceManager.cpp
    src/Scene/GameObject.cpp
    src/Scene/PrefabManager.cpp
    src/Scene/Scene.cpp
    src/Scene/SceneManager.cpp
    src/Scene/Transform.cpp
    src/exceptions/IllegalOperationException.cpp
)
add_library(CBGE-2D::CBGE-2D ALIAS CBGE-2D)

target_compile_features(CBGE-2D PUBLIC cxx_std_20)
target_include_directories(CBGE-2D PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    # Keep older game includes such as "Engine.h" working during migration.
    ${CMAKE_CURRENT_SOURCE_DIR}/include/CBGE-2D
)

# SFML and TGUI occur in the engine's public headers, so their usage
# requirements propagate to games. pugixml is parser-only and stays private.
target_link_libraries(CBGE-2D
    PUBLIC sfml-graphics tgui
    PRIVATE pugixml
)
