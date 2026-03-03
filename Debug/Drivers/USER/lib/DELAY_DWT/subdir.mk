################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/USER/lib/DELAY_DWT/DWT_Delay.c 

OBJS += \
./Drivers/USER/lib/DELAY_DWT/DWT_Delay.o 

C_DEPS += \
./Drivers/USER/lib/DELAY_DWT/DWT_Delay.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/USER/lib/DELAY_DWT/%.o Drivers/USER/lib/DELAY_DWT/%.su Drivers/USER/lib/DELAY_DWT/%.cyclo: ../Drivers/USER/lib/DELAY_DWT/%.c Drivers/USER/lib/DELAY_DWT/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/myFunc/inc" -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/myFunc/inc" -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/USER/lib/DELAY_DWT" -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/USER/lib/LCD_I2C" -I../FATFS/Target -I../FATFS/App -I../USB_HOST/App -I../USB_HOST/Target -I../Middlewares/Third_Party/FatFs/src -I../Middlewares/ST/STM32_USB_Host_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Host_Library/Class/MSC/Inc -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-USER-2f-lib-2f-DELAY_DWT

clean-Drivers-2f-USER-2f-lib-2f-DELAY_DWT:
	-$(RM) ./Drivers/USER/lib/DELAY_DWT/DWT_Delay.cyclo ./Drivers/USER/lib/DELAY_DWT/DWT_Delay.d ./Drivers/USER/lib/DELAY_DWT/DWT_Delay.o ./Drivers/USER/lib/DELAY_DWT/DWT_Delay.su

.PHONY: clean-Drivers-2f-USER-2f-lib-2f-DELAY_DWT

