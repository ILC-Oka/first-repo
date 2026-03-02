################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/Gen/GUIState/Protocol/Protocol.c \
../source/Gen/GUIState/Protocol/ProtocolMain.c 

C_DEPS += \
./source/Gen/GUIState/Protocol/Protocol.d \
./source/Gen/GUIState/Protocol/ProtocolMain.d 

OBJS += \
./source/Gen/GUIState/Protocol/Protocol.o \
./source/Gen/GUIState/Protocol/ProtocolMain.o 


# Each subdirectory must supply rules for building sources it contributes
source/Gen/GUIState/Protocol/%.o: ../source/Gen/GUIState/Protocol/%.c source/Gen/GUIState/Protocol/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: Cross GCC Compiler'
	arm-poky-linux-gnueabi-g++ -DLDEVMON_NO=4 -DNB_V1 -D_LINUX -DUNICODE -D_UNICODE -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/include -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/include/glib-2.0 -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/lib/glib-2.0/include -I"/home/Bitbucket/nsapps/libs/genware/Genifa/include" -I"/home/Bitbucket/nsapps/libs/genware/rdlib/include" -I"/home/Bitbucket/nsapps/trunk/commonLib/Include" -I"/home/Bitbucket/nsapps/trunk/winemu/WINEMUV3" -I"/home/Bitbucket/nsapps/trunk/nsv80_linux/COMMONV3/Include" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Main" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/DevMon" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Gen" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Gen/GUIState/DTCtrl" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Gen/GUIState/Protocol" -I"/home/Bitbucket/nsapps/apps/PLC_DataTrace/source/Gen_XGA" -O0 -g3 -c -fmessage-length=0 -march=armv7-a -mfpu=neon  -mfloat-abi=softfp -mfloat-abi=hard -Wnarrowing -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source-2f-Gen-2f-GUIState-2f-Protocol

clean-source-2f-Gen-2f-GUIState-2f-Protocol:
	-$(RM) ./source/Gen/GUIState/Protocol/Protocol.d ./source/Gen/GUIState/Protocol/Protocol.o ./source/Gen/GUIState/Protocol/ProtocolMain.d ./source/Gen/GUIState/Protocol/ProtocolMain.o

.PHONY: clean-source-2f-Gen-2f-GUIState-2f-Protocol

