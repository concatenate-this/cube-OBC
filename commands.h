#ifndef COMMANDS_H
#define COMMANDS_H

typedef enum {
    CMD_STATUS,
    CMD_LOW_POWER,
    CMD_NORMAL,
    CMD_TELEMETRY,
    CMD_EXIT,
    CMD_INVALID
} CommandType;

int receive_command(char *command, unsigned int size);
CommandType validate_command(const char *command);
int execute_command(OBCState *obc, CommandType command_type);

#endif // COMMANDS_H