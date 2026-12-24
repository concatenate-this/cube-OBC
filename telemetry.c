#include "telemetry.h"

void create_telemetry(OBCState *obc, telemetryPacket *packet){
    packet -> packet_id = obc -> next_packet++;
    obc->packet_cntr++;

    packet->timestamp=time(NULL);
    packet -> sensors = obc-> sensors;
    packet-> crc = 0;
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