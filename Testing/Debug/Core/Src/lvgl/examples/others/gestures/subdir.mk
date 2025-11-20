################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl/examples/others/gestures/lv_example_gestures.c 

OBJS += \
./Core/Src/lvgl/examples/others/gestures/lv_example_gestures.o 

C_DEPS += \
./Core/Src/lvgl/examples/others/gestures/lv_example_gestures.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl/examples/others/gestures/%.o Core/Src/lvgl/examples/others/gestures/%.su Core/Src/lvgl/examples/others/gestures/%.cyclo: ../Core/Src/lvgl/examples/others/gestures/%.c Core/Src/lvgl/examples/others/gestures/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DLV_CONF_INCLUDE_SIMPLE -DLV_LVGL_H_INCLUDE_SIMPLE -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"D:/User/Documents/STM32/workspace/Testing/Core/Src/lvgl" -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2f-examples-2f-others-2f-gestures

clean-Core-2f-Src-2f-lvgl-2f-examples-2f-others-2f-gestures:
	-$(RM) ./Core/Src/lvgl/examples/others/gestures/lv_example_gestures.cyclo ./Core/Src/lvgl/examples/others/gestures/lv_example_gestures.d ./Core/Src/lvgl/examples/others/gestures/lv_example_gestures.o ./Core/Src/lvgl/examples/others/gestures/lv_example_gestures.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2f-examples-2f-others-2f-gestures

