cmake_minimum_required(VERSION 3.19)

# Before project(), which otherwise creates this entry empty: max-pretarget then
# skips its default and the compiler targets the SDK's macOS (26.0).
if (NOT CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum macOS version" FORCE)
endif ()

string(REGEX REPLACE "(.*)/" "" THIS_FOLDER_NAME "${CMAKE_CURRENT_SOURCE_DIR}")
project(${THIS_FOLDER_NAME})

option(C74_BUILD_FAT "Build Universal Externals" OFF) # not supported (you're on your own! :-)
option(ENABLE_LTO "enable link-time / interprocedural optimization" OFF)

# campatible with 3.5
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# use ccache if available
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    message(STATUS "Found ccache in ${CCACHE_PROGRAM}")
    set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE "${CCACHE_PROGRAM}")
endif()

if (ENABLE_LTO_IPO)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT ipo_lto_supported OUTPUT check_lto_ipo_error)
    if(ipo_lto_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
        message(STATUS "IPO / LTO enabled")
    else()
        message(STATUS "IPO / LTO not supported: <${check_lto_ipo_error}>")
    endif()
endif()

message(STATUS "CMAKE_SYSTEM_NAME: ${CMAKE_SYSTEM_NAME}")

if (CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    if (${CMAKE_GENERATOR} MATCHES "Xcode")
            if (${XCODE_VERSION} VERSION_LESS 10)
                message(STATUS "Xcode 10 or higher is required. Please install from the Mac App Store.")
                return ()
            # elseif(${XCODE_VERSION} VERSION_GREATER_EQUAL 12)
            #     set(C74_BUILD_FAT YES)
            endif ()
    endif ()

    if (NOT CMAKE_OSX_ARCHITECTURES)
        if(C74_BUILD_FAT)
            set(CMAKE_OSX_ARCHITECTURES "x86_64;arm64" CACHE STRING "macOS architecture" FORCE)
        else()
            set(CMAKE_OSX_ARCHITECTURES ${CMAKE_SYSTEM_PROCESSOR} CACHE STRING "macOS architecture" FORCE)
        endif()
        message("CMAKE_OSX_ARCHITECTURES set to ${CMAKE_OSX_ARCHITECTURES}")
    endif()

    # i.e check if homebrew is used, set local prefix accordingly
    set(local_prefix "/usr/local")
    execute_process(
        COMMAND brew --prefix
        OUTPUT_VARIABLE homebrew_prefix
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    if(DEFINED homebrew_prefix)
        set(HAS_HOMEBREW 1)
        set(local_prefix ${homebrew_prefix})
    endif()
endif()


MACRO(SUBDIRLIST result curdir)
  FILE(GLOB children RELATIVE ${curdir} ${curdir}/*)
  SET(dirlist "")
  FOREACH(child ${children})
    IF(IS_DIRECTORY ${curdir}/${child})
        LIST(APPEND dirlist ${child})
    ENDIF()
  ENDFOREACH()
  SET(${result} ${dirlist})
ENDMACRO()

enable_testing()

# Build static libraries first (needed by externals)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/source/projects/joy_core)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/source/projects/libdsp)

# mx-code: editor library for joy_code. Added before the project loop, which
# skips thirdparty/, so mxcode_add_external exists for joy_code.
set(MXCODE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/source/thirdparty/mx-code CACHE PATH "mx-code checkout")
if (NOT EXISTS ${MXCODE_DIR}/cmake/mxcode.cmake)
    message(FATAL_ERROR "mx-code not found at ${MXCODE_DIR}: run make setup")
endif ()
set(MAX_SDK_BASE ${CMAKE_CURRENT_SOURCE_DIR}/source/max-sdk-base)
add_subdirectory(${MXCODE_DIR} mx-code)
# joy_code uses the Joy grammar vendored with Joy, and tests against examples/.
set(JOY_CODE_TREE_SITTER_JOY ${CMAKE_CURRENT_SOURCE_DIR}/source/projects/joy/tree-sitter-joy/src)
set(JOY_CODE_EXAMPLES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/examples)

# Generate a project for every folder in the "source/category" folder
# Exclude "joy" (vendored), "joy_core", and "libdsp" (built above) from auto-discovery
SUBDIRLIST(CATEGORY_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/source)
list(REMOVE_ITEM CATEGORY_DIRS thirdparty)
foreach (cat_dir ${CATEGORY_DIRS})
  SUBDIRLIST(PROJECT_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/source/${cat_dir})
  foreach (project_dir ${PROJECT_DIRS})
    if (NOT project_dir STREQUAL "sapf" AND
        NOT project_dir STREQUAL "joy" AND
        NOT project_dir STREQUAL "joy_core" AND
        NOT project_dir STREQUAL "libdsp")
      set(project_path ${CMAKE_CURRENT_SOURCE_DIR}/source/${cat_dir}/${project_dir})
      if (EXISTS "${project_path}/CMakeLists.txt")
        message("Generating: ${project_dir}")
        add_subdirectory(${project_path})
      endif ()
    endif ()
  endforeach ()
endforeach ()
