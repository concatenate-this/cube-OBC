#include <stdio.h>
#include "obc.h"



int main(void){
    sensorData sensor = {25.5f, 3.7f, 0.1f, 0.2f, 0.3f};
    printf("Temperature: %.2f\n", sensor.temperature);
    printf("Battery: %.2f\n", sensor.battery_voltage);
    return 0;
}