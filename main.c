#include <stdio.h>
#include "obc.h"
#include "telemetry.h"
#include <stdlib.h>
#include <string.h>


int main(void) {
    OBCState obc;

    initialise_obc(&obc);
    read_sensors(&obc);
    telemetryPacket packet;
    create_telemetry(&obc, &packet);
    printf("Packet ID: %u\n", packet.packet_id);
    printf("Timestamp: %lld\n", (long long)packet.timestamp);
    printf("Packet Temperature: %.2f\n", packet.sensors.temperature);
    printf("Packets Generated: %u\n", obc.packet_cntr);
    printf("Temperature: %.2f °C\n", obc.sensors.temperature);
    printf("Battery Voltage: %.2f V\n", obc.sensors.battery_voltage);
    printf("Gyroscope X: %.2f deg/s\n", obc.sensors.gyro_x);
    printf("Gyroscope Y: %.2f deg/s\n", obc.sensors.gyro_y);
    printf("Gyroscope Z: %.2f deg/s\n", obc.sensors.gyro_z);
    create_telemetry(&obc, &packet);
    printf("Packet ID: %u\n", packet.packet_id);
    const unsigned char test[] = "123456789";
    


unsigned short result = calculate_crc16(test, 9);

printf("CRC: 0x%04X\n", result);

printf("----------------\n");
printf("Packet CRC: 0x%04X\n", (unsigned int)packet.crc);

transmit_packet(&obc, &packet);

    return 0;
}