//sensorData telemetryPacket OBCState --structs
#ifndef OBC_H
#define OBC_H

#include <stdlib.h>
#include <time.h>

typedef enum{
    NORMAL_MODE,
    LOW_POWER_MODE
}OperatingMode;

typedef struct{
    float temperature;
    float battery_voltage;
    float gyro_x;
    float gyro_y;
    float gyro_z;
} sensorData;


typedef struct{
    sensorData sensors;
    OperatingMode mode;
    unsigned int packet_cntr;
    unsigned int next_packet;
    unsigned int error_cnt;
}OBCState;

void initialise_obc(OBCState *obc);
void read_sensors(OBCState *obc);
void display_status(const OBCState *obc);
#endif