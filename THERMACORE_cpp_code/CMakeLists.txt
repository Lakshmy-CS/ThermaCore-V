cmake_minimum_required(VERSION 3.15)

# 1. Force CMake to bypass validation checks for bare-metal cross-compilers
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# 2. Hardcode the paths BEFORE the project call
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR riscv32)

# Correct toolchain location
set(TOOLCHAIN_BIN_DIR "D:/msys2/ucrt64/bin/")
set(RISCV_TOOLCHAIN_PREFIX "riscv64-unknown-elf-")

set(CMAKE_C_COMPILER   "${TOOLCHAIN_BIN_DIR}${RISCV_TOOLCHAIN_PREFIX}gcc.exe")
set(CMAKE_CXX_COMPILER "${TOOLCHAIN_BIN_DIR}${RISCV_TOOLCHAIN_PREFIX}g++.exe")
set(CMAKE_OBJCOPY      "${TOOLCHAIN_BIN_DIR}${RISCV_TOOLCHAIN_PREFIX}objcopy.exe")

# 3. Initialize the project
project(thermaCore_Firmware C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. RISC-V compiler flags
set(RISCV_FLAGS "-march=rv32i -mabi=ilp32 -O3 -nostdlib -ffreestanding")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${RISCV_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${RISCV_FLAGS}")

#set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -T ${CMAKE_SOURCE_DIR}/link.ld")
add_link_options("-T" "${CMAKE_CURRENT_SOURCE_DIR}/link.ld")

# 5. Build executable
add_executable(thermal_sim
    src.cpp
    temperature.cpp
    buzzer.cpp
    runtime.cpp
)

#6. Generate Verilog HEX after build
add_custom_command(
    TARGET thermal_sim
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY}
            -O verilog
            --verilog-data-width=4
            $<TARGET_FILE:thermal_sim>
            "${CMAKE_BINARY_DIR}/program.hex"
    COMMENT "Generating Verilog-compatible program.hex for Vivado..."
)

add_executable(thermal_test
    test_mul.cpp
    runtime.cpp
)

add_custom_command(
    TARGET thermal_test
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY}
            -O verilog
            --verilog-data-width=4
            $<TARGET_FILE:thermal_test>
            "${CMAKE_BINARY_DIR}/program_test.hex"
    COMMENT "Generating program_test.hex for mul() isolation test..."
)


#to compile
#rm -rf *
#cmake -G "Ninja" ..
#ninja

