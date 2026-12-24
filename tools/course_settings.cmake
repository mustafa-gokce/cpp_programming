# what every target of a project gets, a project includes this file and links each target to course_settings
add_library(course_settings INTERFACE)

# the warnings that show most mistakes, and a function that forgets its return value is an error
target_compile_options(course_settings INTERFACE
    -Wall -Wextra -Werror=return-type
)

# the standard library stops at a wrong index, in every build but the ones for release
target_compile_definitions(course_settings INTERFACE
    $<$<NOT:$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>>:_GLIBCXX_ASSERTIONS>
)

# the optimizer follows the build type, the command line chooses it
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(course_settings INTERFACE -g -O0)
elseif (CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(course_settings INTERFACE -O2)
endif()

# a program for Windows built with MinGW starts without the libraries of the compiler next to it
if (MINGW)
    target_link_options(course_settings INTERFACE -static)
endif()
