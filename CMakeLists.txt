cmake_minimum_required(VERSION 3.16)
project(space_invaders LANGUAGES CXX)

# Set c++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# This assumes the SDL_image source is available in vendored/SDL_image
add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)

# Create your game executable target as usual
add_executable(app src/main.cpp
src/canvas.cpp
src/game.cpp
src/entities.cpp
src/sprites.cpp
src/animations.cpp
)

# Include header files
target_include_directories(app PRIVATE src)

# Link to the actual SDL3 library.
target_link_libraries(app PRIVATE SDL3_image::SDL3_image SDL3::SDL3)
