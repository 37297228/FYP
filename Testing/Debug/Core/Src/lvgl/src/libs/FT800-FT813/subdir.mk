################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl/src/libs/FT800-FT813/EVE_commands.c \
../Core/Src/lvgl/src/libs/FT800-FT813/EVE_supplemental.c 

OBJS += \
./Core/Src/lvgl/src/libs/FT800-FT813/EVE_commands.o \
./Core/Src/lvgl/src/libs/FT800-FT813/EVE_supplemental.o 

C_DEPS += \
./Core/Src/lvgl/src/libs/FT800-FT813/EVE_commands.d \
./Core/Src/lvgl/src/libs/FT800-FT813/EVE_supplemental.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl/src/libs/FT800-FT813/%.o Core/Src/lvgl/src/libs/FT800-FT813/%.su Core/Src/lvgl/src/libs/FT800-FT813/%.cyclo: ../Core/Src/lvgl/src/libs/FT800-FT813/%.c Core/Src/lvgl/src/libs/FT800-FT813/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DLV_LVGL_H_INCLUDE_SIMPLE -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/User/Documents/STM32/workspace/Testing/Core/Src/lvgl" -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2f-src-2f-libs-2f-FT800-2d-FT813

clean-Core-2f-Src-2f-lvgl-2f-src-2f-libs-2f-FT800-2d-FT813:
	-$(RM) ./Core/Src/lvgl/src/libs/FT800-FT813/EVE_commands.cyclo ./Core/Src/lvgl/src/libs/FT800-FT813/EVE_commands.d ./Core/Src/lvgl/src/libs/FT800-FT813/EVE_commands.o ./Core/Src/lvgl/src/libs/FT800-FT813/EVE_commands.su ./Core/Src/lvgl/src/libs/FT800-FT813/EVE_supplemental.cyclo ./Core/Src/lvgl/src/libs/FT800-FT813/EVE_supplemental.d ./Core/Src/lvgl/src/libs/FT800-FT813/EVE_supplemental.o ./Core/Src/lvgl/src/libs/FT800-FT813/EVE_supplemental.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2f-src-2f-libs-2f-FT800-2d-FT813

