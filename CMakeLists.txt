cmake_minimum_required(VERSION 3.14)
project(lab4_list VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Ищем системный Boost; если не нашли — берём локальную папку boost/
find_package(Boost QUIET)

# --- Основной бинарник ---
add_executable(lab4_list main.cpp)
target_compile_features(lab4_list PRIVATE cxx_std_20)
if(Boost_FOUND)
    target_link_libraries(lab4_list PRIVATE Boost::boost)
else()
    target_include_directories(lab4_list PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/boost)
endif()

# --- Тесты ---
enable_testing()

add_executable(tests tests.cpp)
target_link_libraries(tests PRIVATE gtest_main)
target_compile_features(tests PRIVATE cxx_std_20)
if(Boost_FOUND)
    target_link_libraries(tests PRIVATE Boost::boost)
else()
    target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/boost)
endif()

include(GoogleTest)
gtest_discover_tests(tests)

# --- CPack / install ---
set(CPACK_PACKAGE_NAME "lab4_list")
set(CPACK_PACKAGE_VERSION "0.1.0")
set(CPACK_PACKAGE_VENDOR "slavik")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "vvk160@tpu.ru")
set(CPACK_GENERATOR "DEB")

if(DEFINED ENV{GITHUB_RUN_NUMBER})
    set(CPACK_PACKAGE_VERSION "0.1.0.$ENV{GITHUB_RUN_NUMBER}")
endif()

install(TARGETS tests RUNTIME DESTINATION bin)

include(CPack)

target_include_directories(lab4_list PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/boost
)

target_include_directories(tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/boost
)