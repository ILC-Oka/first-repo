################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/gpiaborterror.c \
../source/gpidisplay.c \
../source/gpievent.c \
../source/gpifont.c \
../source/gpigetfunctionaddress.c \
../source/gpimemory.c \
../source/gpitimer.c 

C_DEPS += \
./source/gpiaborterror.d \
./source/gpidisplay.d \
./source/gpievent.d \
./source/gpifont.d \
./source/gpigetfunctionaddress.d \
./source/gpimemory.d \
./source/gpitimer.d 

OBJS += \
./source/gpiaborterror.o \
./source/gpidisplay.o \
./source/gpievent.o \
./source/gpifont.o \
./source/gpigetfunctionaddress.o \
./source/gpimemory.o \
./source/gpitimer.o 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.c source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: Cross GCC Compiler'
	arm-poky-linux-gnueabi-gcc -D_DEBUG -D_LIB -D__GPI_USE_EVENT__ -DUNICODE -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/include -I"/home/Bitbucket/nsapps/libs/genware/Genifa/include" -O0 -g3 -fPIC -c -fmessage-length=0 -Wnarrowing -march=armv7ve -marm -mfpu=neon  -mfloat-abi=hard -mcpu=cortex-a7 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source

clean-source:
	-$(RM) ./source/gpiaborterror.d ./source/gpiaborterror.o ./source/gpidisplay.d ./source/gpidisplay.o ./source/gpievent.d ./source/gpievent.o ./source/gpifont.d ./source/gpifont.o ./source/gpigetfunctionaddress.d ./source/gpigetfunctionaddress.o ./source/gpimemory.d ./source/gpimemory.o ./source/gpitimer.d ./source/gpitimer.o

.PHONY: clean-source

