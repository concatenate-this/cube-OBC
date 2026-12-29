#include "commands.h"
#include "obc.h"
#include <stdio.h>
#include <string.h>

int receive_command(char *command, unsigned int size) {
    // Simulate receiving a command from an external source
    if (command == NULL || size < 2) {
    return 0; }
    printf("Ground Station > ");
    if (fgets(command, size, stdin) == NULL) {
        return 0;
    }
    size_t len = strcspn(command, "\n");
    if (command[len] == '\n') {
    command[len] = '\0';
    } else {
    int ch = getchar();

    if (ch != '\n' && ch != EOF) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 0;
    }
    if (ferror(stdin)) {
        return 0;
    }
    }
    return 1;
}
CommandType validate_command(const char *command){
    if (command == NULL || command[0] == '\0') return CMD_INVALID;
    static const char *const valid_commands[] = { "STATUS", "LOW_POWER", "NORMAL", "TELEMETRY", "EXIT"};
    for (size_t i = 0; i < sizeof(valid_commands) / sizeof(valid_commands[0]); i++) {
        if (strcmp(command, valid_commands[i]) == 0)   return (CommandType)i; // Valid command    
    }
    return CMD_INVALID; // Invalid command
}

int execute_command(OBCState *obc, CommandType command_type) {
    if (obc == NULL) return -1; // Error: Null pointer

    switch (command_type) {
        case CMD_STATUS:
            display_status(obc);
            break;
        case CMD_LOW_POWER:
            printf("Executing LOW_POWER command...\n");
            obc->mode = LOW_POWER_MODE;
            break;
        case CMD_NORMAL:
            printf("Executing NORMAL command...\n");
            obc->mode = NORMAL_MODE;
            break;
        case CMD_TELEMETRY: {
            telemetryPacket packet;
            create_telemetry(obc, &packet);
            transmit_packet(obc, &packet);
            break;
        }
        case CMD_EXIT:
            return 1; // Signal to exit the program
        default:
            return -1; // Error: Invalid command ID
    }
    return 0; // Success
}