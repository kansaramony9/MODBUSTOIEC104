#include "../modbusIEC104Common.h"

int updateValueToShareMemory(int key, datatypeUnion *val, int position, int dtype, int points);

datatypeUnion getValueFromShareMemory(int key, int position, int asdu, int points);

/**
 * @brief Updates connection state for given ip
 *
 * @param ip ip to whose state is to be updated
 * @param state connection state. 1 = Connected, 0 = Disconnected
 */
void updateIEC104ClientState(char *ipAddress, int connectionState);

int readNTFlag(int map);