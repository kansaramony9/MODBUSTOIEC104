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

/**
 * @brief
 *
 * @param onCmdDO Operate P1 parameter in sqlite database
 * @param offCmdDO Operate P2 parameter in sqlite database
 * @param qu
 * @param pulseTimeout
 * @param toggleValue
 * @param ip
 * @return true
 * @return false
 */
bool toggleDoubleDO_HTTPCall(int onCmdDO, int offCmdDO, int qu, int pulseTimeout, int toggleValue, char *ip);

#endif
