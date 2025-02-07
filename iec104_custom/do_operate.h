#ifndef DO_OPERATE_H // Check if the macro is not defined
#define DO_OPERATE_H // Define the macro to prevent future inclusion

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

bool toggleSingleDO(char *doName, int qu, int pulseTimeout, int toggleValue);

bool toggleDoubleDO(int objectAddress, int qu, int pulseTimeout, int toggleValue);

bool toggleSingleDO_HTTPCall(int doNo, int qu, int pulseTimeout, int toggleValue, char *ip);

bool toggleDoubleDO_HTTPCall(int doNo, int qu, int pulseTimeout, int toggleValue);

#endif
