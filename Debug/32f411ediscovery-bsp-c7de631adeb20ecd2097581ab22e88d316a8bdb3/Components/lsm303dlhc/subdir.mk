################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/lsm303dlhc.c 

OBJS += \
./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/lsm303dlhc.o 

C_DEPS += \
./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/lsm303dlhc.d 


# Each subdirectory must supply rules for building sources it contributes
32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/%.o 32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/%.su 32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/%.cyclo: ../32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/%.c 32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/bruno/Documents/upm/Electronica-Master/SEMP/practica1/32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-32f411ediscovery-2d-bsp-2d-c7de631adeb20ecd2097581ab22e88d316a8bdb3-2f-Components-2f-lsm303dlhc

clean-32f411ediscovery-2d-bsp-2d-c7de631adeb20ecd2097581ab22e88d316a8bdb3-2f-Components-2f-lsm303dlhc:
	-$(RM) ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/lsm303dlhc.cyclo ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/lsm303dlhc.d ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/lsm303dlhc.o ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/Components/lsm303dlhc/lsm303dlhc.su

.PHONY: clean-32f411ediscovery-2d-bsp-2d-c7de631adeb20ecd2097581ab22e88d316a8bdb3-2f-Components-2f-lsm303dlhc

