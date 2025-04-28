#include "do_operate.h"

bool toggleSingleDO(char *doName, int qu, int pulseTimeout, int toggleValue)
{
    printf("\n * TOGGLING DO* \n");
    FILE *fp;
    FILE *high;
    char command[250] = {0}, temp[50] = {0}, command1[250] = {0}, command2[150];
    int gpio = 0, no = 0, hl = 1, lw = 0;

    pulseTimeout = pulseTimeout * 1000;

    sprintf(command, "sqlite3 /www/pages/iec104/db/iec104 \"select gpio_no from card where channel='%s'\"", doName);
    printf("\n command = %s", command);
    fp = popen(command, "r");
    fscanf(fp, "%d", &gpio);
    pclose(fp);

    printf("\n Toggling %s, gpio no : %d , qu = %d , pulse timeout : %d , toggle value : %d\n", doName, gpio, qu, pulseTimeout, toggleValue);

    sprintf(command, "/sys/class/gpio/gpio%d/value", gpio);
    high = fopen(command, "w");

    /* Qualifier for the commands is Persistent */
    if (qu == 3)
    {

        fprintf(high, "%d", toggleValue);
        fclose(high);
        return true;
    }

    if (toggleValue == 1)
    {

        printf("\n high to low ");
        fprintf(high, "%d", hl);
        fseek(high, 0, SEEK_SET);
        usleep(pulseTimeout);
        fprintf(high, "%d", lw);
    }

    else if (toggleValue == 0)
    {
        /* Low to High */
        // printf("\n low to high ");
        // fprintf(high, "%d", lw);
        // fseek(high, 0, SEEK_SET);
        // usleep(pulseTimeout);
        // fprintf(high, "%d", hl);

        /* High To Low */

        printf("\n high to low ");
        fprintf(high, "%d", hl);
        fseek(high, 0, SEEK_SET);
        usleep(pulseTimeout);
        fprintf(high, "%d", lw);
    }
    else
    {
        printf("do is not enabled\n");
    }
    fclose(high);
    return true;
}

bool toggleDoubleDO(int objectAddress, int qu, int pulseTimeout, int toggleValue)
{
    printf("\n * TOGGLING Double DO* \n");
    FILE *fdo1, *fdo2, *fsql;
    FILE *high;
    char command1[400] = {0}, command2[400] = {0}, temp[50] = {0};
    int gpioDo1 = 0, gpioDo2 = 0, no = 0, hl = 1, lw = 0;

    pulseTimeout = pulseTimeout * 1000;

    printf("\n4.1");
    sprintf(command1, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT card.gpio_no FROM card INNER JOIN map_for_command map ON card.map = map.mapid AND card.channel = map.operate_p1 WHERE map.object_address='%d';\"", objectAddress);

    printf("\n4.2");
    sprintf(command2, "sqlite3 /www/pages/iec104/db/iec104 \"SELECT card.gpio_no FROM card INNER JOIN map_for_command map ON card.map = map.mapid AND card.channel = map.operate_p2 WHERE map.object_address='%d';\"", objectAddress);
    printf("\n4.3");

    fsql = popen(command1, "r");
    fscanf(fsql, "%d", &gpioDo1);
    pclose(fsql);

    fsql = popen(command2, "r");
    fscanf(fsql, "%d", &gpioDo2);
    pclose(fsql);
    printf("\n4.4");

    printf("\n Toggling objectAddress %d, gpio 1 : %d , gpio 2 : %d, qu = %d , pulse timeout : %d , toggle value : %d\n", objectAddress, gpioDo1, gpioDo2, qu, pulseTimeout, toggleValue);

    memset(command1, '\0', sizeof(command1));
    memset(command2, '\0', sizeof(command2));

    /* Qualifier for the commands is Persistent */
    if (qu == 3)
    {
        sprintf(command1, "/sys/class/gpio/gpio%d/value", gpioDo1);
        fdo1 = fopen(command1, "w");

        sprintf(command2, "/sys/class/gpio/gpio%d/value", gpioDo2);
        fdo2 = fopen(command2, "w");

        if (toggleValue == 2)
        {

            fprintf(fdo2, "%d", hl);
            fprintf(fdo1, "%d", lw);
        }
        else if (toggleValue == 1)
        {
            fprintf(fdo2, "%d", lw);
            fprintf(fdo1, "%d", hl);
        }
        fclose(fdo2);
        fclose(fdo1);
        return true;
        // fprintf(fdo1, "%d", toggleValue);
        // fclose(fdo1);
        // fprintf(fdo2, "%d", toggleValue);
        // fclose(fdo2);
        // return true;
    }

    if (toggleValue == 1)
    {
        sprintf(command1, "/sys/class/gpio/gpio%d/value", gpioDo1);
        high = fopen(command1, "w");
    }
    else if (toggleValue == 2)
    {
        sprintf(command1, "/sys/class/gpio/gpio%d/value", gpioDo2);
        high = fopen(command1, "w");
    }

    if (toggleValue == 2)
    {
        /* High To Low */
        printf("\n high to low ");
        fprintf(high, "%d", hl);

        fseek(high, 0, SEEK_SET);
        usleep(pulseTimeout);
        fprintf(high, "%d", lw);
    }
    else if (toggleValue == 1)
    {
        /* Low to High */

        printf("\n low to high ");
        fprintf(high, "%d", hl);
        fseek(high, 0, SEEK_SET);
        usleep(pulseTimeout);
        fprintf(high, "%d", lw);
    }
    else
    {
        printf("do is not enabled\n");
    }
    fclose(high);
    return true;
}

bool toggleSingleDO_HTTPCall(int doNo, int qu, int pulseTimeout, int toggleValue, char *ip)
{

    /**
     * @brief Sample URL
     * curl -X POST http://192.168.100.180/doOperate -d "io=1&value=1&qualifier=2"
     */
    FILE *fp;
    FILE *high;
    char command[1024] = {0}, url[100] = {0}, data[100] = {0}, httpResponse[1024] = {'\0'}, temp[1024] = {'\0'};
    int total_size = 0;
    printf("\n * TOGGLING DO HTTP CALL* \n");
    printf("\r\n Toggling Relay %d for ip %s, qualifier : %d, toggle value : %d, pulse : %d", doNo, ip, qu, toggleValue, pulseTimeout);

    sprintf(url, "http://%s/doOperate", ip);

    sprintf(data, "io=%d&value=%d&qualifier=%d", doNo, toggleValue, qu);

    snprintf(command, sizeof(command), "curl -X POST %s -d \"%s\" -i", url, data);

    printf("\r\n Curl command : %s", command);

    // Open a pipe to the command for reading
    fp = popen(command, "r");

    if (fp == NULL)
    {
        perror("popen");
        return 1;
    }

    // if (fgets(httpResponse, sizeof(httpResponse), fp) == NULL)
    // {
    //     return false;
    // }

    // Read the output of the command and store it in the httpResponse array
    while (fgets(temp, sizeof(temp), fp) != NULL)
    {
        size_t len = strlen(temp);

        // Ensure we don't overflow the httpResponse array
        if (total_size + len >= sizeof(temp))
        {
            // Truncate if the response size exceeds the temp
            len = sizeof(temp) - total_size - 1;
            temp[len] = '\0'; // Null-terminate the temp after truncation
        }

        // Append the temp content to httpResponse
        memcpy(httpResponse + total_size, temp, len);
        total_size += len; // Update the total size of the response

        memset(temp, '\0', sizeof(temp));
    }
    // // Read and display the output of the command
    // while ( != NULL)
    // {
    printf("\r\n HTTP Response : %s", httpResponse);
    // }

    if (strstr(httpResponse, "HTTP/1.1 200") != NULL)
    {
        return true;
    }

    // Close the pipe
    pclose(fp);

    return 0;

    // // Execute the curl command using system()
    // int result = system(command);

    // // Check if curl executed successfully (exit code 0 means success)
    // if (result != 0)
    // {
    //     printf("Error executing curl command.\n");
    //     return false;
    // }

    // printf("POST request sent successfully.\n");

    // return true;
}

bool toggleDoubleDO_HTTPCall(int onCmdDO, int offCmdDO, int qu, int pulseTimeout, int toggleValue, char *ip)
{

    /**
     * @brief Sample URL
     * curl -X POST http://192.168.100.180/doOperate -d "io=1&value=1&qualifier=2"
     */
    FILE *fp;
    FILE *high;
    char command[1024] = {0}, url[100] = {0}, data[100] = {0}, httpResponse[1024] = {'\0'}, temp[1024] = {'\0'};
    int total_size = 0;
    int doNo;
    printf("\n * TOGGLING Double command DO HTTP CALL* \n");
    printf("\r\n Args, on cmd do : Relay %d, off cmd do : Relay %d, ip %s, qualifier : %d, toggle value : %d, pulse : %d", onCmdDO, offCmdDO, ip, qu, toggleValue, pulseTimeout);

    if (toggleValue == 2)
    {
        doNo = onCmdDO;
        toggleValue = 1; // for ON status in http requires 1
        printf("\r\n Toggling ON Command, Relay %d for ip %s, qualifier : %d, toggle value : %d, pulse : %d", doNo, ip, qu, toggleValue, pulseTimeout);
    }
    else if (toggleValue == 1)
    {
        doNo = offCmdDO;
        toggleValue = 1; // for OFF status in http requires 0
        printf("\r\n Toggling OFF Command, Relay %d for ip %s, qualifier : %d, toggle value : %d, pulse : %d", doNo, ip, qu, toggleValue, pulseTimeout);
    }
    else
    {
        return false;
    }

    sprintf(url, "http://%s/doOperate", ip);

    sprintf(data, "io=%d&value=%d&qualifier=%d", doNo, toggleValue, qu);

    snprintf(command, sizeof(command), "curl -X POST %s -d \"%s\" -i", url, data);

    printf("\r\n Curl command : %s", command);

    // Open a pipe to the command for reading
    fp = popen(command, "r");

    if (fp == NULL)
    {
        perror("popen");
        return 1;
    }

    // if (fgets(httpResponse, sizeof(httpResponse), fp) == NULL)
    // {
    //     return false;
    // }

    // Read the output of the command and store it in the httpResponse array
    while (fgets(temp, sizeof(temp), fp) != NULL)
    {
        size_t len = strlen(temp);

        // Ensure we don't overflow the httpResponse array
        if (total_size + len >= sizeof(temp))
        {
            // Truncate if the response size exceeds the temp
            len = sizeof(temp) - total_size - 1;
            temp[len] = '\0'; // Null-terminate the temp after truncation
        }

        // Append the temp content to httpResponse
        memcpy(httpResponse + total_size, temp, len);
        total_size += len; // Update the total size of the response

        memset(temp, '\0', sizeof(temp));
    }
    // // Read and display the output of the command
    // while ( != NULL)
    // {
    printf("\r\n HTTP Response : %s", httpResponse);
    // }

    if (strstr(httpResponse, "HTTP/1.1 200") != NULL)
    {
        return true;
    }

    // Close the pipe
    pclose(fp);

    return 0;

    // // Execute the curl command using system()
    // int result = system(command);

    // // Check if curl executed successfully (exit code 0 means success)
    // if (result != 0)
    // {
    //     printf("Error executing curl command.\n");
    //     return false;
    // }

    // printf("POST request sent successfully.\n");

    // return true;
}
