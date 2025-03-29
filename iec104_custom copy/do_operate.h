#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

bool toggleSingleDO(char *doName, int qu, int pulseTimeout, int toggleValue);

bool toggleDoubleDO(int objectAddress, int qu, int pulseTimeout, int toggleValue);