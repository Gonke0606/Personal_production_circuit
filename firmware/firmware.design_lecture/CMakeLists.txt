cmake_minimum_required(VERSION 3.10)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")

set(CMAKE_C_COMPILER arm-none-eabi-gcc CACHE STRING "arm-none-eabi-gcc")
set(CMAKE_CXX_COMPILER arm-none-eabi-g++ CACHE STRING "arm-none-eabi-g++")
set(AS arm-none-eabi-gcc  CACHE STRING "arm-none-eabi-as")
set(CMAKE_AR arm-none-eabi-ar CACHE STRING "arm-none-eabi-ar")
set(CMAKE_LD arm-none-eabi-ld CACHE STRING "arm-none-eabi-ld")
set(NM arm-none-eabi-nm CACHE STRING "arm-none-eabi-nm")
set(OBJCOPY arm-none-eabi-objcopy CACHE STRING "arm-none-eabi-objcopy")
set(OBJDUMP arm-none-eabi-objdump CACHE STRING "arm-none-eabi-objdump")
set(READELF arm-none-eabi-readelf CACHE STRING "arm-none-eabi-readelf")
set(CMAKE_RANLIB arm-none-eabi-ranlib CACHE STRING "arm-none-eabi-ranlib")

enable_language(C)
enable_language(CXX)
enable_language(ASM)

# project name and language to use
project(design_lecture CXX)
string(ASCII 27 Esc)
if(CMAKE_BUILD_TYPE STREQUAL "")
  set(CMAKE_BUILD_TYPE Release)
endif()

# set compiler option
set(COMPILER_OPT_FLAGS "-O2 -march=armv7e-m -mtune=cortex-m4")
set(COMMON_COMPILER_FLAGS "-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -DUSE_HAL_DRIVER -DSTM32F413xx -Wall -Wextra -Wno-missing-field-initializers -Wno-attributes -fdata-sections -fsingle-precision-constant -ffunction-sections  ${COMPILER_OPT_FLAGS}")
set(CMAKE_C_FLAGS "${COMMON_COMPILER_FLAGS} -std=gnu99 -Wno-unused-parameter -Wno-address-of-packed-member ${CMAKE_C_FLAGS}")
set(CMAKE_C_FLAGS_DEBUG "-g")
set(CMAKE_C_FLAGS_RELEASE "")
set(CMAKE_CXX_FLAGS "${COMMON_COMPILER_FLAGS} ${CMAKE_CXX_FLAGS} -std=gnu++17")
set(CMAKE_CXX_FLAGS_DEBUG "-g")
set(CMAKE_CXX_FLAGS_RELEASE "")
set(CMAKE_ASM_FLAGS "${COMMON_COMPILER_FLAGS} ${CMAKE_ASM_FLAGS}")
set(CMAKE_ASM_FLAGS_DEBUG "-g")
set(CMAKE_ASM_FLAGS_RELEASE "")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ビルド時にgitのハッシュ値を取得
add_custom_target(
    version_hpp ALL
    COMMAND ${CMAKE_COMMAND}
    -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
    -DBINARY_DIR=${CMAKE_BINARY_DIR}
    -P ${CMAKE_CURRENT_SOURCE_DIR}/version/git_hash.cmake
)

# Echo compile flags
message("Build type:\n\t${CMAKE_BUILD_TYPE}")
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  message("Compile flags:\n\t${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_DEBUG}")
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
  message("Compile flags:\n\t${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_RELEASE}")
else()
  message("Compile flags:\n\t${CMAKE_CXX_FLAGS}")
endif()

include_directories("include" "etl/include" "CubeMX/Core/Inc" "CubeMX/Drivers/CMSIS/Device/ST/STM32F4xx/Include" "CubeMX/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc" "CubeMX/Middlewares/ST/STM32_USB_Device_Library/Core/Inc" "CubeMX/Drivers/CMSIS/Include" "CubeMX/Drivers/CMSIS/Device/ST/STM32F4xx/Include" "CubeMX/Drivers/STM32F4xx_HAL_Driver/Inc" "CubeMX/Drivers/STM32F4xx_HAL_Driver/Inc/Legacy" "CubeMX/USB_DEVICE/App" "CubeMX/USB_DEVICE/Target")
include_directories(${CMAKE_BINARY_DIR})

set(CMAKE_EXE_LINKER_FLAGS "-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -march=armv7e-m  -specs=nosys.specs -specs=nano.specs -T ${CMAKE_SOURCE_DIR}/CubeMX/stm32f413rgtx_flash.ld -lc -lm  -Wl,--gc-sections -u _printf_float -Wl,-Map=${CMAKE_PROJECT_NAME}.map -Wl,--print-memory-usage")

file(GLOB MAIN_SOURCE "src/*.cpp" "src/*.c")
file(GLOB CUBEMX_SOURCE "CubeMX/Core/Src/*.c" "CubeMX/*.s" "CubeMX/Drivers/STM32F4xx_HAL_Driver/Src/*.c" "CubeMX/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Src/*.c" "CubeMX/Middlewares/ST/STM32_USB_Device_Library/Core/Src/*.c" "CubeMX/USB_DEVICE/App/*.c" "CubeMX/USB_DEVICE/Target/*.c")
file(GLOB VERSION_SOURCE "build/version.cpp")
list(REMOVE_ITEM CUBEMX_SOURCE "${CMAKE_SOURCE_DIR}/CubeMX/Core/Src/main.c")
list(REMOVE_ITEM CUBEMX_SOURCE "${CMAKE_SOURCE_DIR}/CubeMX/Core/Src/stm32f4xx_it.c")

add_library(cube-lib ${CUBEMX_SOURCE})
add_executable(${PROJECT_NAME}.elf ${MAIN_SOURCE} ${VERSION_SOURCE})
target_link_libraries(${PROJECT_NAME}.elf cube-lib)

add_custom_target(${PROJECT_NAME}.hex ALL
    COMMAND arm-none-eabi-objcopy --output-format=ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex DEPENDS ${PROJECT_NAME}.elf)

if(EXISTS /proc/sys/fs/binfmt_misc/WSLInterop)
  # WINDOWS(WSL)
  add_custom_target(write COMMAND make -j8 COMMAND /mnt/c/Program\ Files/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/STM32_Programmer_CLI.exe -c port=SWD -d ./${PROJECT_NAME}.elf -s )
elseif(EXISTS /Applications/STMicroelectronics)
  # MAC
  add_custom_target(write COMMAND make -j8 COMMAND /Applications/STMicroelectronics/STM32Cube/STM32CubeProgrammer/STM32CubeProgrammer.app/Contents/MacOs/bin/STM32_Programmer_CLI -c port=SWD -d ./${PROJECT_NAME}.elf -s )
else()
  # Native LINUX
  add_custom_target(write COMMAND make -j8 COMMAND sudo /usr/local/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/STM32_Programmer.sh -c port=SWD -d ./${PROJECT_NAME}.elf -s )
endif()
