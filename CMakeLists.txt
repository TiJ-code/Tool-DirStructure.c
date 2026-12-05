cmake_minimum_required(VERSION 3.16)

project(c_dir_structure LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

configure_file(template.xml template.xml COPYONLY)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBXML2 REQUIRED IMPORTED_TARGET libxml-2.0)
execute_process(
  COMMAND pkg-config --libs --static libxml-2.0
  OUTPUT_VARIABLE LIBXML2_STATIC_LINK_FLAGS
  OUTPUT_STRIP_TRAILING_WHITESPACE
  COMMAND_ERROR_IS_FATAL ANY
)
separate_arguments(LIBXML2_STATIC_LINK_FLAGS NATIVE_COMMAND
                   "${LIBXML2_STATIC_LINK_FLAGS}")

set(SOURCES src/main.c)

add_executable(structure ${SOURCES})
target_include_directories(structure PRIVATE include)
target_compile_options(structure PRIVATE -Wall -Wextra)
target_link_libraries(structure PRIVATE PkgConfig::LIBXML2)

add_executable(structure-static ${SOURCES})
target_include_directories(structure-static PRIVATE include)
target_compile_options(structure-static PRIVATE -Wall -Wextra)
target_link_options(structure-static PRIVATE ${LIBXML2_STATIC_LINK_FLAGS})
target_link_libraries(structure-static PRIVATE PkgConfig::LIBXML2)
