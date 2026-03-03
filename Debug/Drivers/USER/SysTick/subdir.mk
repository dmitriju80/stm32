################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/USER/SysTick/stm32f10x_systick.c \
../Drivers/USER/SysTick/systick.c 

OBJS += \
./Drivers/USER/SysTick/stm32f10x_systick.o \
./Drivers/USER/SysTick/systick.o 

C_DEPS += \
./Drivers/USER/SysTick/stm32f10x_systick.d \
./Drivers/USER/SysTick/systick.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/USER/SysTick/%.o Drivers/USER/SysTick/%.su Drivers/USER/SysTick/%.cyclo: ../Drivers/USER/SysTick/%.c Drivers/USER/SysTick/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/USER/GLCD" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/myFunc/inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-USER-2f-SysTick

clean-Drivers-2f-USER-2f-SysTick:
	-$(RM) ./Drivers/USER/SysTick/stm32f10x_systick.cyclo ./Drivers/USER/SysTick/stm32f10x_systick.d ./Drivers/USER/SysTick/stm32f10x_systick.o ./Drivers/USER/SysTick/stm32f10x_systick.su ./Drivers/USER/SysTick/systick.cyclo ./Drivers/USER/SysTick/systick.d ./Drivers/USER/SysTick/systick.o ./Drivers/USER/SysTick/systick.su

.PHONY: clean-Drivers-2f-USER-2f-SysTick

