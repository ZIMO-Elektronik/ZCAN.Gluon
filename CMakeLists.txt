cmake_minimum_required(VERSION 3.25 FATAL_ERROR)

# ZIMO CMake utilities, only for the library's own build: consumers must not
# need the internal server. Before project() because PROJECT_IS_TOP_LEVEL is
# not set yet, hence the directory check
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  include(FetchContent)
  FetchContent_Declare(
    CMakeModules
    GIT_REPOSITORY "https://gitea.zimo.at:3000/ZIMO/CMakeModules.git"
    GIT_TAG v0.14.0)
  FetchContent_MakeAvailable(CMakeModules)
endif()

project(
  ZCAN_Gluon
  VERSION 0.1.0
  LANGUAGES C)

if(PROJECT_IS_TOP_LEVEL)
  # Pin exactly C99 here: consumers like IAR 7.40 stop at C99, so a newer host
  # default (gcc 15: C23) must not let later constructs slip through
  set(CMAKE_C_STANDARD 99)
  set(CMAKE_C_STANDARD_REQUIRED ON)
  set(CMAKE_C_EXTENSIONS OFF)
endif()

add_library(
  ZCAN_Gluon STATIC
  src/zcan_msg.c
  src/zcan_sys.c
  src/zcan_acc.c
  src/zcan_veh.c
  src/zcan_train.c
  src/zcan_tse.c
  src/zcan_data.c
  src/zcan_info.c
  src/zcan_net.c
  src/zcan_rcs.c
  src/zcan_panel.c
  src/zcan_file.c
  src/zcan_ftrans.c)
add_library(ZCAN::Gluon ALIAS ZCAN_Gluon)

target_include_directories(ZCAN_Gluon PUBLIC include)
target_compile_features(ZCAN_Gluon PUBLIC c_std_99)

if(PROJECT_IS_TOP_LEVEL)
  # Strict warnings only when building the library itself, consumers keep their own flags
  if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_common_warnings(ZCAN_Gluon PRIVATE -Werror)
    target_common_errors(ZCAN_Gluon PRIVATE)
    # Host tests see the same enum sizes as the targets: arm-none-eabi and
    # IAR default to the smallest fitting type, host GCC to int. PUBLIC so the
    # test executable agrees with the library on struct layout
    target_compile_options(ZCAN_Gluon PUBLIC -fshort-enums)
  endif()
  include(CTest)
  add_subdirectory(tests)

  # Shared ZIMO style; replaced only on a successful download so an offline
  # configure keeps the committed copy
  file(DOWNLOAD
       "https://github.com/ZIMO-Elektronik/.github/raw/master/data/.clang-format"
       ${CMAKE_BINARY_DIR}/.clang-format STATUS CLANG_FORMAT_DL)
  list(GET CLANG_FORMAT_DL 0 CLANG_FORMAT_DL_CODE)
  if(CLANG_FORMAT_DL_CODE EQUAL 0)
    configure_file(${CMAKE_BINARY_DIR}/.clang-format
                   ${CMAKE_CURRENT_SOURCE_DIR}/.clang-format COPYONLY)
  endif()
  file(REMOVE ${CMAKE_BINARY_DIR}/.clang-format)

  # cmake --build build --target ZCAN_GluonDocs -> build/docs/html/index.html
  find_program(
    SPHINX_BUILD sphinx-build HINTS ${CMAKE_CURRENT_SOURCE_DIR}/.venv/Scripts
                                    ${CMAKE_CURRENT_SOURCE_DIR}/.venv/bin)
  if(SPHINX_BUILD)
    add_custom_target(
      ZCAN_GluonDocs
      COMMAND ${SPHINX_BUILD} -b html ${CMAKE_CURRENT_SOURCE_DIR}/docs
              ${CMAKE_BINARY_DIR}/docs/html
      USES_TERMINAL)
  endif()

  # cmake --build build --target ZCAN_GluonFormat
  file(GLOB_RECURSE FORMAT_FILES CONFIGURE_DEPENDS include/*.h src/*.c tests/*.c)
  add_clang_format_target(ZCAN_GluonFormat OPTIONS -i FILES ${FORMAT_FILES})
endif()
