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
        -Wswitch-default
        -Wnon-virtual-dtor
        -Woverloaded-virtual
        -Wdouble-promotion
        -Wzero-as-null-pointer-constant
        -Wdisabled-optimization
        -Wmissing-include-dirs
        -Wno-missing-field-initializers
    )

    # warnings that only GCC knows
    if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        list(APPEND COURSE_WARNINGS
            -Wlogical-op
            -Wnoexcept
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

    # for the C++ files only
    foreach (warning ${COURSE_WARNINGS})
        add_compile_options($<$<COMPILE_LANGUAGE:CXX>:${warning}>)
    endforeach()
endif()
