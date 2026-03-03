################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/USER/GLCD/AsciiLib.c \
../Drivers/USER/GLCD/GLCD.c \
../Drivers/USER/GLCD/HzLib.c 

OBJS += \
./Drivers/USER/GLCD/AsciiLib.o \
./Drivers/USER/GLCD/GLCD.o \
./Drivers/USER/GLCD/HzLib.o 

C_DEPS += \
./Drivers/USER/GLCD/AsciiLib.d \
./Drivers/USER/GLCD/GLCD.d \
./Drivers/USER/GLCD/HzLib.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/USER/GLCD/%.o Drivers/USER/GLCD/%.su Drivers/USER/GLCD/%.cyclo: ../Drivers/USER/GLCD/%.c Drivers/USER/GLCD/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/myFunc/inc" -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/myFunc/inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-USER-2f-GLCD

clean-Drivers-2f-USER-2f-GLCD:
	-$(RM) ./Drivers/USER/GLCD/AsciiLib.cyclo ./Drivers/USER/GLCD/AsciiLib.d ./Drivers/USER/GLCD/AsciiLib.o ./Drivers/USER/GLCD/AsciiLib.su ./Drivers/USER/GLCD/GLCD.cyclo ./Drivers/USER/GLCD/GLCD.d ./Drivers/USER/GLCD/GLCD.o ./Drivers/USER/GLCD/GLCD.su ./Drivers/USER/GLCD/HzLib.cyclo ./Drivers/USER/GLCD/HzLib.d ./Drivers/USER/GLCD/HzLib.o ./Drivers/USER/GLCD/HzLib.su

.PHONY: clean-Drivers-2f-USER-2f-GLCD

