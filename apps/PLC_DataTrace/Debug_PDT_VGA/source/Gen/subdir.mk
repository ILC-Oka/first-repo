################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/Gen/GAction.c \
../source/Gen/GDBObject.c \
../source/Gen/GPLC_DATATRACE_VGA_GUIState.c \
../source/Gen/GPLC_DATATRACE_VGA_GUIStateScreen.c \
../source/Gen/GPanel00000.c \
../source/Gen/GPanel00001.c \
../source/Gen/GPanel00001Frame00001.c \
../source/Gen/GPanel00001Frame00001Panel000.c \
../source/Gen/GPanel00001Frame00001Panel001.c \
../source/Gen/GPanel00001Frame00001Panel002.c \
../source/Gen/GPanel00001Frame00001Panel003.c \
../source/Gen/GPanel00005.c \
../source/Gen/GResStringLocale0.c \
../source/Gen/GResStringLocale1.c \
../source/Gen/GResStringLocale2.c \
../source/Gen/GResStringLocale3.c \
../source/Gen/GResStringLocale4.c \
../source/Gen/GResStringLocale5.c \
../source/Gen/GResStringLocale6.c \
../source/Gen/GResStringLocale7.c \
../source/Gen/GResource.c \
../source/Gen/GScript.c \
../source/Gen/GWindow00002.c \
../source/Gen/GWindow00003.c \
../source/Gen/GWindow00004.c 

C_DEPS += \
./source/Gen/GAction.d \
./source/Gen/GDBObject.d \
./source/Gen/GPLC_DATATRACE_VGA_GUIState.d \
./source/Gen/GPLC_DATATRACE_VGA_GUIStateScreen.d \
./source/Gen/GPanel00000.d \
./source/Gen/GPanel00001.d \
./source/Gen/GPanel00001Frame00001.d \
./source/Gen/GPanel00001Frame00001Panel000.d \
./source/Gen/GPanel00001Frame00001Panel001.d \
./source/Gen/GPanel00001Frame00001Panel002.d \
./source/Gen/GPanel00001Frame00001Panel003.d \
./source/Gen/GPanel00005.d \
./source/Gen/GResStringLocale0.d \
./source/Gen/GResStringLocale1.d \
./source/Gen/GResStringLocale2.d \
./source/Gen/GResStringLocale3.d \
./source/Gen/GResStringLocale4.d \
./source/Gen/GResStringLocale5.d \
./source/Gen/GResStringLocale6.d \
./source/Gen/GResStringLocale7.d \
./source/Gen/GResource.d \
./source/Gen/GScript.d \
./source/Gen/GWindow00002.d \
./source/Gen/GWindow00003.d \
./source/Gen/GWindow00004.d 

OBJS += \
./source/Gen/GAction.o \
./source/Gen/GDBObject.o \
./source/Gen/GPLC_DATATRACE_VGA_GUIState.o \
./source/Gen/GPLC_DATATRACE_VGA_GUIStateScreen.o \
./source/Gen/GPanel00000.o \
./source/Gen/GPanel00001.o \
./source/Gen/GPanel00001Frame00001.o \
./source/Gen/GPanel00001Frame00001Panel000.o \
./source/Gen/GPanel00001Frame00001Panel001.o \
./source/Gen/GPanel00001Frame00001Panel002.o \
./source/Gen/GPanel00001Frame00001Panel003.o \
./source/Gen/GPanel00005.o \
./source/Gen/GResStringLocale0.o \
./source/Gen/GResStringLocale1.o \
./source/Gen/GResStringLocale2.o \
./source/Gen/GResStringLocale3.o \
./source/Gen/GResStringLocale4.o \
./source/Gen/GResStringLocale5.o \
./source/Gen/GResStringLocale6.o \
./source/Gen/GResStringLocale7.o \
./source/Gen/GResource.o \
./source/Gen/GScript.o \
./source/Gen/GWindow00002.o \
./source/Gen/GWindow00003.o \
./source/Gen/GWindow00004.o 


# Each subdirectory must supply rules for building sources it contributes
source/Gen/%.o: ../source/Gen/%.c source/Gen/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: Cross GCC Compiler'
	arm-poky-linux-gnueabi-g++ -DLDEVMON_NO=4 -DNB_V1 -D_LINUX -DUNICODE -D_UNICODE -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/include -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/include/glib-2.0 -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/lib/glib-2.0/include -I"/home/Bitbucket/nsapps/libs/genware/Genifa/include" -I"/home/Bitbucket/nsapps/libs/genware/rdlib/include" -I"/home/Bitbucket/nsapps/trunk/commonLib/Include" -I"/home/Bitbucket/nsapps/trunk/winemu/WINEMUV3" -I"/home/Bitbucket/nsapps/trunk/nsv80_linux/COMMONV3/Include" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Main" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/DevMon" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Gen" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Gen/GUIState/DTCtrl" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Gen/GUIState/Protocol" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Gen_XGA" -O0 -g3 -c -fmessage-length=0 -march=armv7-a -mfpu=neon  -mfloat-abi=softfp -mfloat-abi=hard -Wnarrowing -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source-2f-Gen

clean-source-2f-Gen:
	-$(RM) ./source/Gen/GAction.d ./source/Gen/GAction.o ./source/Gen/GDBObject.d ./source/Gen/GDBObject.o ./source/Gen/GPLC_DATATRACE_VGA_GUIState.d ./source/Gen/GPLC_DATATRACE_VGA_GUIState.o ./source/Gen/GPLC_DATATRACE_VGA_GUIStateScreen.d ./source/Gen/GPLC_DATATRACE_VGA_GUIStateScreen.o ./source/Gen/GPanel00000.d ./source/Gen/GPanel00000.o ./source/Gen/GPanel00001.d ./source/Gen/GPanel00001.o ./source/Gen/GPanel00001Frame00001.d ./source/Gen/GPanel00001Frame00001.o ./source/Gen/GPanel00001Frame00001Panel000.d ./source/Gen/GPanel00001Frame00001Panel000.o ./source/Gen/GPanel00001Frame00001Panel001.d ./source/Gen/GPanel00001Frame00001Panel001.o ./source/Gen/GPanel00001Frame00001Panel002.d ./source/Gen/GPanel00001Frame00001Panel002.o ./source/Gen/GPanel00001Frame00001Panel003.d ./source/Gen/GPanel00001Frame00001Panel003.o ./source/Gen/GPanel00005.d ./source/Gen/GPanel00005.o ./source/Gen/GResStringLocale0.d ./source/Gen/GResStringLocale0.o ./source/Gen/GResStringLocale1.d ./source/Gen/GResStringLocale1.o ./source/Gen/GResStringLocale2.d ./source/Gen/GResStringLocale2.o ./source/Gen/GResStringLocale3.d ./source/Gen/GResStringLocale3.o ./source/Gen/GResStringLocale4.d ./source/Gen/GResStringLocale4.o ./source/Gen/GResStringLocale5.d ./source/Gen/GResStringLocale5.o ./source/Gen/GResStringLocale6.d ./source/Gen/GResStringLocale6.o ./source/Gen/GResStringLocale7.d ./source/Gen/GResStringLocale7.o ./source/Gen/GResource.d ./source/Gen/GResource.o ./source/Gen/GScript.d ./source/Gen/GScript.o ./source/Gen/GWindow00002.d ./source/Gen/GWindow00002.o ./source/Gen/GWindow00003.d ./source/Gen/GWindow00003.o ./source/Gen/GWindow00004.d ./source/Gen/GWindow00004.o

.PHONY: clean-source-2f-Gen

