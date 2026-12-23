# strict warnings as errors, CMake reads this file at the end of every project() call of tools/build.py
if (CMAKE_CURRENT_SOURCE_DIR MATCHES "/(dep|_deps)/")
    # a dependency builds with its own flags
    set_property(DIRECTORY PROPERTY COMPILE_OPTIONS "")
elseif (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    # warnings that GCC and Clang know
    set(COURSE_WARNINGS
        -Wall
        -Wextra
        -Wpedantic
        -pedantic-errors
        -Werror
        -Wconversion
        -Wsign-conversion
        -Wold-style-cast
        -Wfloat-equal
        -Wundef
        -Wredundant-decls
        -Wwrite-strings
        -Wpointer-arith
        -Wcast-qual
        -Wcast-align
        -Wformat=2
        -Wnon-virtual-dtor
        -Woverloaded-virtual
        -Wdouble-promotion
        -Wzero-as-null-pointer-constant
        -Wdisabled-optimization
        -Wmissing-include-dirs
    )

    # warnings that only GCC knows
    if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        list(APPEND COURSE_WARNINGS
            -Wlogical-op
            -Wtrampolines
            -Wduplicated-cond
            -Wduplicated-branches
            -Wshift-overflow=2
            -Walloc-zero
            -Walloca
            -Wsuggest-attribute=format
            -Wsuggest-attribute=noreturn
            -Wvector-operation-performance
        )
    endif()

    # Catch2 as one file of a project builds without the warnings of the course, some MinGW compilers need big object files
    set(COURSE_CATCH2_SOURCES catch_amalgamated.cpp catch/catch_amalgamated.cpp)
    if (MINGW)
        set_source_files_properties(${COURSE_CATCH2_SOURCES} PROPERTIES COMPILE_FLAGS "-w -Wa,-mbig-obj")
    else()
        set_source_files_properties(${COURSE_CATCH2_SOURCES} PROPERTIES COMPILE_FLAGS -w)
    endif()

    # for the C++ files only
    foreach (warning ${COURSE_WARNINGS})
        add_compile_options($<$<COMPILE_LANGUAGE:CXX>:${warning}>)
    endforeach()
endif()
