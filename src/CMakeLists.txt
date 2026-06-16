# Source files
set(SOURCE_FILES
    alphacom-font-extractor.c
    command-line.c
    process-font.c
)

# Create the main executable
add_executable(alphacom-font-extractor ${SOURCE_FILES})

# Include directories
target_include_directories(alphacom-font-extractor PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/optparse
)

# Cross-platform compiler flags
if(MSVC)
    # Visual Studio
    target_compile_options(alphacom-font-extractor PRIVATE /W4)
    target_compile_options(alphacom-font-extractor PRIVATE /wd4996)
else()
    # GCC/Clang (Linux, Mac, MinGW)
    target_compile_options(alphacom-font-extractor PRIVATE -Wall -Wextra -pedantic)
    
    if(APPLE)
        # Mac-specific settings
        target_compile_options(alphacom-font-extractor PRIVATE -fPIC)
        set_target_properties(alphacom-font-extractor PROPERTIES
            MACOSX_DEPLOYMENT_TARGET "10.9"
        )
    elif(UNIX)
        # Linux-specific settings
        target_compile_options(alphacom-font-extractor PRIVATE -fPIC)
    endif()
endif()
