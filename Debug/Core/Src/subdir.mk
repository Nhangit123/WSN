################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/LoRa.c \
../Core/Src/crc_check.c \
../Core/Src/doamdat.c \
../Core/Src/main.c \
../Core/Src/monitor.c \
../Core/Src/net.c \
../Core/Src/net_operate.c \
../Core/Src/net_start.c \
../Core/Src/net_variable.c \
../Core/Src/read_realtime.c \
../Core/Src/read_uid.c \
../Core/Src/sht31.c \
../Core/Src/stm32f1xx_hal_msp.c \
../Core/Src/stm32f1xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f1xx.c 

OBJS += \
./Core/Src/LoRa.o \
./Core/Src/crc_check.o \
./Core/Src/doamdat.o \
./Core/Src/main.o \
./Core/Src/monitor.o \
./Core/Src/net.o \
./Core/Src/net_operate.o \
./Core/Src/net_start.o \
./Core/Src/net_variable.o \
./Core/Src/read_realtime.o \
./Core/Src/read_uid.o \
./Core/Src/sht31.o \
./Core/Src/stm32f1xx_hal_msp.o \
./Core/Src/stm32f1xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f1xx.o 

C_DEPS += \
./Core/Src/LoRa.d \
./Core/Src/crc_check.d \
./Core/Src/doamdat.d \
./Core/Src/main.d \
./Core/Src/monitor.d \
./Core/Src/net.d \
./Core/Src/net_operate.d \
./Core/Src/net_start.d \
./Core/Src/net_variable.d \
./Core/Src/read_realtime.d \
./Core/Src/read_uid.d \
./Core/Src/sht31.d \
./Core/Src/stm32f1xx_hal_msp.d \
./Core/Src/stm32f1xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f1xx.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/LoRa.cyclo ./Core/Src/LoRa.d ./Core/Src/LoRa.o ./Core/Src/LoRa.su ./Core/Src/crc_check.cyclo ./Core/Src/crc_check.d ./Core/Src/crc_check.o ./Core/Src/crc_check.su ./Core/Src/doamdat.cyclo ./Core/Src/doamdat.d ./Core/Src/doamdat.o ./Core/Src/doamdat.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/monitor.cyclo ./Core/Src/monitor.d ./Core/Src/monitor.o ./Core/Src/monitor.su ./Core/Src/net.cyclo ./Core/Src/net.d ./Core/Src/net.o ./Core/Src/net.su ./Core/Src/net_operate.cyclo ./Core/Src/net_operate.d ./Core/Src/net_operate.o ./Core/Src/net_operate.su ./Core/Src/net_start.cyclo ./Core/Src/net_start.d ./Core/Src/net_start.o ./Core/Src/net_start.su ./Core/Src/net_variable.cyclo ./Core/Src/net_variable.d ./Core/Src/net_variable.o ./Core/Src/net_variable.su ./Core/Src/read_realtime.cyclo ./Core/Src/read_realtime.d ./Core/Src/read_realtime.o ./Core/Src/read_realtime.su ./Core/Src/read_uid.cyclo ./Core/Src/read_uid.d ./Core/Src/read_uid.o ./Core/Src/read_uid.su ./Core/Src/sht31.cyclo ./Core/Src/sht31.d ./Core/Src/sht31.o ./Core/Src/sht31.su ./Core/Src/stm32f1xx_hal_msp.cyclo ./Core/Src/stm32f1xx_hal_msp.d ./Core/Src/stm32f1xx_hal_msp.o ./Core/Src/stm32f1xx_hal_msp.su ./Core/Src/stm32f1xx_it.cyclo ./Core/Src/stm32f1xx_it.d ./Core/Src/stm32f1xx_it.o ./Core/Src/stm32f1xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f1xx.cyclo ./Core/Src/system_stm32f1xx.d ./Core/Src/system_stm32f1xx.o ./Core/Src/system_stm32f1xx.su

.PHONY: clean-Core-2f-Src

