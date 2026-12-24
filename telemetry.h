#ifndef TELEMETRY_H
#define TELEMETRY_H

#include "obc.h"
typedef struct{
    unsigned int packet_id;
    time_t timestamp;
    sensorData sensors;
    unsigned short crc;
} telemetryPacket;

void create_telemetry(OBCState *obc, telemetryPacket *packet);
unsigned short calculate_crc16(const unsigned char *data,unsigned int length);
#endif