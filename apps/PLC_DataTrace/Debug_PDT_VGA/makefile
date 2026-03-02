################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include source/Main/subdir.mk
-include source/Gen/GUIState/Protocol/subdir.mk
-include source/Gen/GUIState/DTCtrl/subdir.mk
-include source/Gen/subdir.mk
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C++M_DEPS)),)
-include $(C++M_DEPS)
endif
ifneq ($(strip $(C++_DEPS)),)
-include $(C++_DEPS)
endif
ifneq ($(strip $(CCM_DEPS)),)
-include $(CCM_DEPS)
endif
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(CPP_DEPS)),)
-include $(CPP_DEPS)
endif
ifneq ($(strip $(CXXM_DEPS)),)
-include $(CXXM_DEPS)
endif
ifneq ($(strip $(CXX_DEPS)),)
-include $(CXX_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := PDT_VGA
BUILD_ARTIFACT_EXTENSION :=
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 

# All Target
all:
	+@$(MAKE) --no-print-directory pre-build && $(MAKE) --no-print-directory main-build

# Main-build Target
main-build: PDT_VGA

# Tool invocations
PDT_VGA: $(OBJS) $(USER_OBJS) makefile $(OPTIONAL_TOOL_DEPS)   /home/Bitbucket/nsapps/libs/genware/fpilib/fpilinux/Debug_TI/libfpilinux.a /home/Bitbucket/nsapps/libs/genware/rdlib/Debug_TI/librdlib.a /home/Bitbucket/nsapps/trunk/EXTFONT_V7/Debug_TI/libEXTFONT_V7.a /home/Bitbucket/nsapps/trunk/winemu/Debug_TI/libwinemu.a /home/Bitbucket/nsapps/trunk/commonLib/Debug_TI/libcommonLib.a /home/Bitbucket/nsapps/trunk/VLA_msg/Debug_TI/libVLA_msg.a
	@echo 'Building target: $@'
	@echo 'Invoking: Cross G++ Linker'
	arm-poky-linux-gnueabi-g++ -L"/home/Bitbucket/nsapps/apps/PLC_DataTrace/../../libs/FgwLinux/Release/libARM" -L"/home/Bitbucket/nsapps/apps/PLC_DataTrace/../../libs/FCIPCore/ARM/lib" -L"/home/Bitbucket/nsapps/apps/PLC_DataTrace/../../libs/nsv3api/Debug_TI" --sysroot=/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi -Wl,-dynamic-linker,/lib/ld-linux-armhf.so.3 -o "PDT_VGA" $(OBJS) $(USER_OBJS) $(LIBS) "" "" "/home/Bitbucket/nsapps/libs/genware/fpilib/fpilinux/Debug_TI/libfpilinux.a" "/home/Bitbucket/nsapps/libs/genware/rdlib/Debug_TI/librdlib.a" "/home/Bitbucket/nsapps/trunk/EXTFONT_V7/Debug_TI/libEXTFONT_V7.a" "/home/Bitbucket/nsapps/trunk/winemu/Debug_TI/libwinemu.a" "/home/Bitbucket/nsapps/trunk/commonLib/Debug_TI/libcommonLib.a" "/home/Bitbucket/nsapps/trunk/VLA_msg/Debug_TI/libVLA_msg.a" -lX11 -lImlib2 -lXi -lXrender -lpthread -lrt -lgdk_pixbuf-2.0 -lm -lgobject-2.0 -lgmodule-2.0 -lEmAccessShmem -lFgwApp -lEmAccessCS1Inner -lEmAccessFile -lEmAccessFINS -lEmAccessNoEvent -lEmAccessSRAM -lFgwScm
	@echo 'Finished building target: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) PDT_VGA
	-@echo ' '

pre-build:
	-echo /home/Bitbucket/nsapps
	-@echo ' '

.PHONY: all clean dependents main-build pre-build

-include ../makefile.targets
