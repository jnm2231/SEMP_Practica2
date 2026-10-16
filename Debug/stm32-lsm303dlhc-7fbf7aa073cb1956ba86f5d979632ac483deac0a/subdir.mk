################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/lsm303dlhc.c 

OBJS += \
./stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/lsm303dlhc.o 

C_DEPS += \
./stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/lsm303dlhc.d 


# Each subdirectory must supply rules for building sources it contributes
stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/%.o stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/%.su stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/%.cyclo: ../stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/%.c stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/bruno/Documents/upm/Electronica-Master/SEMP/practica1/32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3" -I"C:/Users/bruno/Documents/upm/Electronica-Master/SEMP/practica1/stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-stm32-2d-lsm303dlhc-2d-7fbf7aa073cb1956ba86f5d979632ac483deac0a

clean-stm32-2d-lsm303dlhc-2d-7fbf7aa073cb1956ba86f5d979632ac483deac0a:
	-$(RM) ./stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/lsm303dlhc.cyclo ./stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/lsm303dlhc.d ./stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/lsm303dlhc.o ./stm32-lsm303dlhc-7fbf7aa073cb1956ba86f5d979632ac483deac0a/lsm303dlhc.su

.PHONY: clean-stm32-2d-lsm303dlhc-2d-7fbf7aa073cb1956ba86f5d979632ac483deac0a

