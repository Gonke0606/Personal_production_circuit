find_package(Git)
if(GIT_FOUND)
  execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
        WORKING_DIRECTORY ${SOURCE_DIR}
        OUTPUT_VARIABLE GIT_SHA_BOARD
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
  execute_process(
        COMMAND ${GIT_EXECUTABLE} config user.name
        WORKING_DIRECTORY ${SOURCE_DIR}
        OUTPUT_VARIABLE GIT_USER_NAME
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
else()
  set(GIT_HASH "Git not found")
endif()

configure_file(${SOURCE_DIR}/version/version.hpp.in version.hpp @ONLY)

