# CMakeList.txt : CMake project for GameEngine, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (GameEngine 
    "GameEngine.cpp" 
    "Application.cpp"
    "Application.h"
    "Logger.cpp"
    "Logger.h"
    "GameState.h"
    "GameState.cpp"
    "RenderAdapter.h"
    "SFMLRenderAdapter.cpp"
    "SFMLRenderAdapter.h"
    "InputManager.cpp"
    "InputManager.h"
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET GameEngine PROPERTY CXX_STANDARD 17)
endif()

target_link_libraries(GameEngine sfml-graphics sfml-window sfml-system)

# TODO: Add tests and install targets if needed.
