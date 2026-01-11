# Toolchain for arm-none-eabi in D:/arm_tool/bin
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# explicit full paths to compilers in your toolchain folder
set(CMAKE_C_COMPILER "D:/arm_tool/bin/arm-none-eabi-gcc.exe")
set(CMAKE_CXX_COMPILER "D:/arm_tool/bin/arm-none-eabi-g++.exe")
set(CMAKE_ASM_COMPILER "D:/arm_tool/bin/arm-none-eabi-gcc.exe")

# useful tools
set(AR "D:/arm_tool/bin/arm-none-eabi-ar.exe")
set(OBJCOPY "D:/arm_tool/bin/arm-none-eabi-objcopy.exe")
set(SIZE "D:/arm_tool/bin/arm-none-eabi-size.exe")

# avoid try_compile linking issues for cross compile
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
