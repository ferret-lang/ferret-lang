cmake_minimum_required(VERSION 4.2)

project(flc
  VERSION 0.0.1
  LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(flc
  src/main.c
  src/token.c
  src/lexer.c
)

target_include_directories(flc PRIVATE
  ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(flc PRIVATE
  -Wall
  -Wextra
  -Wpedantic
)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux"
   AND NOT CMAKE_CROSSCOMPILING)

  target_compile_options(flc PRIVATE
    -g
    -O0
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
  )

  target_link_options(flc PRIVATE
    -fsanitize=address,undefined
  )

endif()
