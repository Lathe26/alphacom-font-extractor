# Unity Test Framework integration
# Download Unity from: https://github.com/ThrowTheSwitch/Unity

# Add Unity include directory
set(UNITY_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/unity")

# Check if Unity is already in the project
if(NOT EXISTS "${UNITY_INCLUDE_DIR}/unity.h")
    message(STATUS "Unity framework not found. Please download it from:")
    message(STATUS "https://github.com/ThrowTheSwitch/Unity")
    message(STATUS "Extract to: ${UNITY_INCLUDE_DIR}/")
endif()

# Helper: create a Unity test executable and register it with CTest.
# Usage: add_unity_test(<name> [extra_source ...])
function(add_unity_test TEST_NAME)
    add_executable(${TEST_NAME}
        "${CMAKE_CURRENT_SOURCE_DIR}/${TEST_NAME}.c"
        "${UNITY_INCLUDE_DIR}/unity.c"
        ${ARGN}
    )

    target_include_directories(${TEST_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${UNITY_INCLUDE_DIR}"
        "${CMAKE_SOURCE_DIR}/src"
        "${CMAKE_SOURCE_DIR}/include"
        "${CMAKE_SOURCE_DIR}/external/optparse"
    )

    # Cross-platform compiler flags for tests
    if(MSVC)
        # Visual Studio
        target_compile_options(${TEST_NAME} PRIVATE /W4)
        target_compile_options(${TEST_NAME} PRIVATE /wd4996)
    else()
        # GCC/Clang (Linux, Mac, MinGW)
        target_compile_options(${TEST_NAME} PRIVATE -Wall -Wextra -pedantic)

        if(APPLE)
            # Mac-specific settings
            target_compile_options(${TEST_NAME} PRIVATE -fPIC)
        elif(UNIX)
            # Linux-specific settings
            target_compile_options(${TEST_NAME} PRIVATE -fPIC)
        endif()
    endif()

    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endfunction()

# --- Test executables ---

add_unity_test(test-command-line
    "${CMAKE_SOURCE_DIR}/src/command-line.c"
)

add_unity_test(test-process-font
    "${CMAKE_SOURCE_DIR}/src/process-font.c"
)
