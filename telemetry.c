#include "telemetry.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void create_telemetry(OBCState *obc, telemetryPacket *packet){
    unsigned char buffer[TELEMETRY_SIZE];
    
    packet-> packet_id = obc -> next_packet++;
    obc->packet_cntr++;

    packet->timestamp=time(NULL);
    packet -> sensors = obc-> sensors;
    unsigned int length = serialize_telemetry(packet,buffer);
    packet ->crc = calculate_crc16(buffer,length);
    
}

unsigned short calculate_crc16(const unsigned char *data,unsigned int length){
    unsigned short crc = 0xFFFF;
    /*CRC-16 CCITT FALSE
    initial value- 0xffff
    polynomial- 0x1021
    CRC width ofc 16 bits
    */
    //polynomial-0x1021- 0001 0000 0010 00010
    for(unsigned int i = 0; i<length; i++){
        crc^=(unsigned short)data[i]<<8;
        for (unsigned int i = 0; i<8;i++){
            if (crc & 0x8000) crc= (unsigned short)((crc<<1) ^ 0x1021);
            else crc=(unsigned short)(crc<<1);
        }
    }
    return crc;
}

unsigned int serialize_telemetry(const telemetryPacket *packet, unsigned char *buffer){
    unsigned int offset=0;
    memcpy(buffer+offset, &packet->packet_id, sizeof(packet->packet_id));
    offset+= sizeof(packet->packet_id);
    memcpy(buffer+offset, &packet->timestamp, sizeof(packet->timestamp));
    offset+= sizeof(packet->timestamp);
    memcpy(buffer+offset, &packet->sensors.temperature, sizeof(packet->sensors.temperature));
    offset+= sizeof(packet->sensors.temperature);
    memcpy(buffer+offset, &packet->sensors.battery_voltage, sizeof(packet->sensors.battery_voltage));
    offset+= sizeof(packet->sensors.battery_voltage);

    memcpy(buffer+offset, &packet->sensors.gyro_x, sizeof(packet->sensors.gyro_x));
    offset+= sizeof(packet->sensors.gyro_x);
    memcpy(buffer+offset, &packet->sensors.gyro_y, sizeof(packet->sensors.gyro_y));
    offset+= sizeof(packet->sensors.gyro_y);
    memcpy(buffer+offset, &packet->sensors.gyro_z, sizeof(packet->sensors.gyro_z));
    offset+= sizeof(packet->sensors.gyro_z);

    return offset;
}

void transmit_packet(OBCState *obc, const telemetryPacket *packet){
    unsigned char buffer[TELEMETRY_SIZE +2];
    unsigned int  length = serialize_telemetry(packet,buffer);
    buffer[length] = (unsigned char)(packet->crc >> 8);
    buffer[length + 1] = (unsigned char)(packet->crc & 0xFF);
    length += 2;  
    // Transmit the buffer
    unsigned char received[TELEMETRY_SIZE + 2];
    memcpy(received, buffer, length);
    if (rand() % 100 < 10) {
    received[0] ^= 0x01;
    printf("Transmission corruption simulated.\n");
}
    unsigned short received_crc = ((unsigned short)received[length - 2] << 8) | received[length - 1];
    unsigned short calculated_crc = calculate_crc16(received, length - 2);
    if (received_crc == calculated_crc) {
        printf("Packet transmitted successfully. CRC matches.\n");
        
    } else {
        printf("Packet transmission failed. CRC mismatch.\n");
        obc->error_cnt++;
    }
}