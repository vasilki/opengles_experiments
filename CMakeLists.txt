cmake_minimum_required(VERSION 4.4)
project(opengles_experiments VERSION 0.1.0)

include(CTest)
enable_testing()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

#add_subdirectory(eswb/src/lib)

if (MSVC)
    # warning level 4 and all warnings as errors
    #add_compile_options(/W4 /WX)
else()
    # lots of warnings and all warnings as errors
    #add_compile_options(-Wall -Wextra -pedantic -Werror)
    #add_compile_options(-Wall)
endif()

add_compile_options(-D_GNU_SOURCE)

find_package(SDL2 CONFIG REQUIRED)
find_package(Freetype REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR} 
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/inc/gglib)


set(SOURCES 
    src/main.c
    src/init.c
    src/draw.c
    src/gglib/gles2_loader.c
    src/gglib/shader.c
    src/gglib/matrix.c    
    src/gglib/private.c    
    src/gglib/primitives.c    
    src/gglib/contextmng.c    
)

add_executable(opengles_experiments ${SOURCES})
target_link_libraries(opengles_experiments 
    PRIVATE 
        SDL2::SDL2
        Freetype::Freetype
        )

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "${CMAKE_CURRENT_BINARY_DIR}/assets"
    COMMENT "Copying assets"
)

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)