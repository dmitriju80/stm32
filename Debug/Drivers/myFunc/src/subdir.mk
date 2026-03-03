################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/myFunc/src/RUS_WORD.c \
../Drivers/myFunc/src/callback.c \
../Drivers/myFunc/src/menu.c \
../Drivers/myFunc/src/myfunc.c \
../Drivers/myFunc/src/name.c \
../Drivers/myFunc/src/nameevents.c \
../Drivers/myFunc/src/namerooms.c \
../Drivers/myFunc/src/pushButtom.c 

OBJS += \
./Drivers/myFunc/src/RUS_WORD.o \
./Drivers/myFunc/src/callback.o \
./Drivers/myFunc/src/menu.o \
./Drivers/myFunc/src/myfunc.o \
./Drivers/myFunc/src/name.o \
./Drivers/myFunc/src/nameevents.o \
./Drivers/myFunc/src/namerooms.o \
./Drivers/myFunc/src/pushButtom.o 

C_DEPS += \
./Drivers/myFunc/src/RUS_WORD.d \
./Drivers/myFunc/src/callback.d \
./Drivers/myFunc/src/menu.d \
./Drivers/myFunc/src/myfunc.d \
./Drivers/myFunc/src/name.d \
./Drivers/myFunc/src/nameevents.d \
./Drivers/myFunc/src/namerooms.d \
./Drivers/myFunc/src/pushButtom.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/myFunc/src/%.o Drivers/myFunc/src/%.su Drivers/myFunc/src/%.cyclo: ../Drivers/myFunc/src/%.c Drivers/myFunc/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/myFunc/inc" -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/myFunc/inc" -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/USER/lib/DELAY_DWT" -I"D:/MY/STM32F407VE/DEV/FireSystemNew/Drivers/USER/lib/LCD_I2C" -I../FATFS/Target -I../FATFS/App -I../USB_HOST/App -I../USB_HOST/Target -I../Middlewares/Third_Party/FatFs/src -I../Middlewares/ST/STM32_USB_Host_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Host_Library/Class/MSC/Inc -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-myFunc-2f-src

clean-Drivers-2f-myFunc-2f-src:
	-$(RM) ./Drivers/myFunc/src/RUS_WORD.cyclo ./Drivers/myFunc/src/RUS_WORD.d ./Drivers/myFunc/src/RUS_WORD.o ./Drivers/myFunc/src/RUS_WORD.su ./Drivers/myFunc/src/callback.cyclo ./Drivers/myFunc/src/callback.d ./Drivers/myFunc/src/callback.o ./Drivers/myFunc/src/callback.su ./Drivers/myFunc/src/menu.cyclo ./Drivers/myFunc/src/menu.d ./Drivers/myFunc/src/menu.o ./Drivers/myFunc/src/menu.su ./Drivers/myFunc/src/myfunc.cyclo ./Drivers/myFunc/src/myfunc.d ./Drivers/myFunc/src/myfunc.o ./Drivers/myFunc/src/myfunc.su ./Drivers/myFunc/src/name.cyclo ./Drivers/myFunc/src/name.d ./Drivers/myFunc/src/name.o ./Drivers/myFunc/src/name.su ./Drivers/myFunc/src/nameevents.cyclo ./Drivers/myFunc/src/nameevents.d ./Drivers/myFunc/src/nameevents.o ./Drivers/myFunc/src/nameevents.su ./Drivers/myFunc/src/namerooms.cyclo ./Drivers/myFunc/src/namerooms.d ./Drivers/myFunc/src/namerooms.o ./Drivers/myFunc/src/namerooms.su ./Drivers/myFunc/src/pushButtom.cyclo ./Drivers/myFunc/src/pushButtom.d ./Drivers/myFunc/src/pushButtom.o ./Drivers/myFunc/src/pushButtom.su

.PHONY: clean-Drivers-2f-myFunc-2f-src

