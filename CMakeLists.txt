cmake_minimum_required(VERSION 3.13.4)

project(OLAS)

find_package(OpenGL REQUIRED)

add_executable(${PROJECT_NAME} main.cpp)

add_subdirectory(Adder)

#                Download all the Submodule
find_package(Git QUIET)
if(Git FOUND AND EXISTS "${PROJECT_SOURCE_DIR}/.git")
# Update submodule as needed
    option(GIT_SUBMODULE "Check submodules during build" ON)
    if(GIT_SUBMODULE)
        message(STATUS "Submodule update")
        execute_process(COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive
                        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                        RESULT_VARIABLE GIT_SUBMOD_RESULT)               
        if(NOT GIT_SUBMOD_RESULT EQUAL "0")
            message(FATAL_ERROR "git submodule update --init failed with ${GIT_RESULT}, please check")
        endif()
    endif()
endif()

#     CHECK ALL THE SUBMODULES
if(NOT EXISTS "${PROJECT_SOURCE_DIR}/external_modules/glfw/CMakeLists.txt")
    message(FATAL_ERROR "The glfw submodules was not downloaded! GIT_SUBMODULE was turned off or failed.")
endif()


add_subdirectory(external/glfw)

target_include_directories(${PROJECT_NAME}
    PUBLIC Adder
    PUBLIC external/glfw/include
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE adder
    PRIVATE glfw
    PRIVATE OpenGL::GL
)