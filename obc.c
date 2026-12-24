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
    obc->sensors.temperature=0.0f;
    obc->sensors.battery_voltage=5.0f;
    obc->sensors.gyro_x=0.0f;
    obc->sensors.gyro_y=0.0f;
    obc->sensors.gyro_z=0.0f;
    srand((unsigned int) time (NULL));
}

void read_sensors(OBCState *obc){
    //generating random sensor values (for now).
    /*
    temp: -20c to 60c
    voltage: 3v to 5v
    gyro readings: -250deg/s to 250deg/s
    */
    
    //value = min + random*(max-min)
    obc->sensors.temperature=-20.0f+ (((float)rand()/RAND_MAX)*80.0f);
    obc->sensors.battery_voltage=3.0f+(((float)rand()/RAND_MAX)*2.0f);
    obc->sensors.gyro_x=-250.0f+(((float)rand()/RAND_MAX)*500.0f);
    obc->sensors.gyro_y=-250.0f+(((float)rand()/RAND_MAX)*500.0f);
    obc->sensors.gyro_z=-250.0f+(((float)rand()/RAND_MAX)*500.0f);
}

