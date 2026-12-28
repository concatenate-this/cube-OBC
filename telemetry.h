#ifndef TELEMETRY_H
#define TELEMETRY_H

#define TELEMETRY_SIZE (sizeof(unsigned int) + sizeof(time_t) + 5 * sizeof(float))

#include "obc.h"
typedef struct{
    unsigned int packet_id;
    time_t timestamp;
    sensorData sensors;
    unsigned short crc;
} telemetryPacket;

void create_telemetry(OBCState *obc, telemetryPacket *packet);
unsigned short calculate_crc16(const unsigned char *data,unsigned int length);
unsigned int serialize_telemetry(const telemetryPacket *packet, unsigned char *buffer);
void transmit_packet(OBCState *obc, const telemetryPacket *packet);
#endif