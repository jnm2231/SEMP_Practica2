################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery.c \
../32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_accelerometer.c \
../32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_gyroscope.c 

OBJS += \
./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery.o \
./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_accelerometer.o \
./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_gyroscope.o 

C_DEPS += \
./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery.d \
./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_accelerometer.d \
./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_gyroscope.d 


# Each subdirectory must supply rules for building sources it contributes
32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/%.o 32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/%.su 32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/%.cyclo: ../32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/%.c 32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/bruno/Documents/upm/Electronica-Master/SEMP/practica1/32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3" -I"C:/Users/bruno/Documents/upm/Electronica-Master/SEMP/practica1/Components" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-32f411ediscovery-2d-bsp-2d-c7de631adeb20ecd2097581ab22e88d316a8bdb3

clean-32f411ediscovery-2d-bsp-2d-c7de631adeb20ecd2097581ab22e88d316a8bdb3:
	-$(RM) ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery.cyclo ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery.d ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery.o ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery.su ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_accelerometer.cyclo ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_accelerometer.d ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_accelerometer.o ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_accelerometer.su ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_gyroscope.cyclo ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_gyroscope.d ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_gyroscope.o ./32f411ediscovery-bsp-c7de631adeb20ecd2097581ab22e88d316a8bdb3/stm32f411e_discovery_gyroscope.su

.PHONY: clean-32f411ediscovery-2d-bsp-2d-c7de631adeb20ecd2097581ab22e88d316a8bdb3

