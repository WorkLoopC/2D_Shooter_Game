cmake_minimum_required(VERSION 3.28)
project(Game)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)
add_compile_options(-Wall -Wextra)
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
find_package(Boost REQUIRED)
file(GLOB SRC_FILES CONFIGURE_DEPENDS "src/*.cpp")
add_executable(${PROJECT_NAME} ${SRC_FILES})
target_link_libraries(Game PRIVATE 
    sfml-graphics 
    sfml-window 
    sfml-system 
    Boost::boost
)

add_custom_target(run
    DEPENDS ${PROJECT_NAME}
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
