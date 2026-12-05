cmake_minimum_required(VERSION 3.16)

project(c_dir_structure LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

configure_file(template.xml template.xml COPYONLY)

find_package(PkgConfig REQUIRED)
if(EXISTS "/usr/local/lib/pkgconfig/libxml-2.0.pc")
  set(ENV{PKG_CONFIG_PATH}
      "/usr/local/lib/pkgconfig:$ENV{PKG_CONFIG_PATH}")
endif()
pkg_check_modules(LIBXML2 REQUIRED libxml-2.0)
execute_process(
  COMMAND pkg-config --libs --static libxml-2.0
  OUTPUT_VARIABLE LIBXML2_STATIC_LINK_FLAGS
  OUTPUT_STRIP_TRAILING_WHITESPACE
  COMMAND_ERROR_IS_FATAL ANY
)
separate_arguments(LIBXML2_STATIC_LINK_FLAGS NATIVE_COMMAND
                   "${LIBXML2_STATIC_LINK_FLAGS}")

set(SOURCES
        src/main.c
        src/config.c
        src/input.c
        src/path.c
        src/project.c
        src/filesystem.c
        src/template.c
        src/schema.c
        src/schema_definition.c
        src/schema_utils.c
        src/schema_template.c
)

add_executable(dir-structure ${SOURCES})
target_include_directories(dir-structure PRIVATE include ${LIBXML2_INCLUDE_DIRS})
target_compile_definitions(dir-structure PRIVATE LIBXML_STATIC)
target_compile_options(dir-structure PRIVATE -Wall -Wextra)
target_link_options(dir-structure PRIVATE -static)
target_link_libraries(dir-structure PRIVATE ${LIBXML2_STATIC_LINK_FLAGS})

include(CTest)

if(BUILD_TESTING)
  file(GLOB TEST_SCRIPTS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.ctest"
  )

  foreach(TEST_SCRIPT IN LISTS TEST_SCRIPTS)
    get_filename_component(TEST_NAME "${TEST_SCRIPT}" NAME_WE)

    add_test(
      NAME "${TEST_NAME}"
      COMMAND ${CMAKE_COMMAND}
        "-DTEST_EXECUTABLE=$<TARGET_FILE:dir-structure>"
        "-DTEST_BINARY_DIR=${CMAKE_CURRENT_BINARY_DIR}"
        "-DVERSION_FILE=${CMAKE_CURRENT_SOURCE_DIR}/VERSION"
        -P "${TEST_SCRIPT}"
    )
  endforeach()
endif()
