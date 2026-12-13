cmake_minimum_required(VERSION 3.20)
project(ModusEngine CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_TOOLCHAIN_FILE "C:/Users/Lunar/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "" FORCE)

find_package(Jolt CONFIG REQUIRED)
find_package(Vulkan REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(flecs CONFIG REQUIRED)
find_package(unofficial-luau CONFIG REQUIRED)

add_executable(ModusEngine 
    "ModusEngine.cpp"
    "Core/Time.cpp"
    "ECS/World.cpp"
    "Physics/PhysicsManager.cpp"
    "Scripting/LuauManager.cpp"
)

target_include_directories(ModusEngine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(ModusEngine PRIVATE 
    Jolt::Jolt
    Vulkan::Vulkan
    glfw
    glm::glm
    $<IF:$<TARGET_EXISTS:flecs::flecs>,flecs::flecs,flecs::flecs_static>
    unofficial::luau::Luau.Compiler
    unofficial::luau::Luau.Ast
    unofficial::luau::Luau.VM
    unofficial::luau::Luau.Common
)

if(MSVC)
    target_compile_options(ModusEngine PRIVATE /utf-8)
endif()