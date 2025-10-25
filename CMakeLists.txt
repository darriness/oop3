
cmake_minimum_required(VERSION 3.14) 
project(oop3 CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(src)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)


set(SRC_FILES
    src/Point.cpp
    src/Figure.cpp
    src/Rectangle.cpp
    src/Rhombus.cpp
    src/Trapezoid.cpp
    src/Array.cpp
)

set(MAIN_FILE main.cpp)

set(TEST_FILE tests/test.cpp)


add_executable(${PROJECT_NAME} ${MAIN_FILE} ${SRC_FILES})

add_executable(${PROJECT_NAME}_test ${TEST_FILE} ${SRC_FILES})

target_link_libraries(${PROJECT_NAME}_test GTest::gtest_main)

enable_testing()

add_test(NAME RunUnitTests COMMAND ${PROJECT_NAME}_test)
