################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../odissa_104.c 

OBJS += \
./odissa_104.o 

C_DEPS += \
./odissa_104.d 


# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Cross GCC Compiler'
	arm-linux-gnueabihf-gcc -I/home/maitik/Desktop/maitik_pc/101-104/lib60870-2.1.1/lib60870-C/src/hal/inc -I/home/maitik/Desktop/maitik_pc/101-104/lib60870-2.1.1/lib60870-C/src/inc/api -I/home/maitik/Desktop/maitik_pc/101-104/lib60870-2.1.1/lib60870-C/src/hal/tls -O3 -g3 -Wall -c -fmessage-length=0 -v -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


