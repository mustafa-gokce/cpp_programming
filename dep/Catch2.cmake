# the pinned Catch2 for the tests of one project, a project includes this file before its test executable
if (DEFINED COURSE_CATCH2_DIRECTORY)
    # tools/build.py has built the same version once for all projects
    find_package(Catch2 3 REQUIRED CONFIG PATHS ${COURSE_CATCH2_DIRECTORY} NO_DEFAULT_PATH NO_CMAKE_FIND_ROOT_PATH)
elseif (EXISTS ${CMAKE_CURRENT_LIST_DIR}/Catch2/CMakeLists.txt)
    # build it as a part of this project
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/Catch2 ${CMAKE_CURRENT_BINARY_DIR}/Catch2)
else()
    message(FATAL_ERROR "Catch2 is missing, get it with: git submodule update --init")
endif()
