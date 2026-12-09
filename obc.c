#include "obc.h"
#include <stdlib.h>
#include <time.h>

void initialise_obc(OBCState *obc){ //use -> instead of . because obc is pointer to a struct...
    // don't initialise new obcstate variable inside here, why create a local object when
    //we already have a ptr to a struct

    obc->mode = NORMAL_MODE;
    obc->packet_cntr=0;
    obc->error_cnt = 0;
    obc->next_packet=1;
    obc->temperature=0.0f;
    obc->battery_voltage=5.0f;
    obc->gyro_x=0.0f;
    obc->gyro_y=0.0f;
    obc->gyro_z=0.0f;
    srand((unsigned int) time (NULL));
}

void read_sensor(OBCState *obc){
    //generating random sensor values (for now).
    /*
    temp: -20c to 60c
    voltage: 3v to 5v
    gyro readings: -250deg/s to 250deg/s
    */
    
}