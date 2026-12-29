#ifndef COMMANDS_H
#define COMMANDS_H
int receive_command(char *command, unsigned int size);
int validate_command(const char *command);
void execute_command(OBCState *obc, int command_id);
/*
CMD_01 - display health
CMD_02 - display current sensor readings
CMD_03 - reset packet counter
CMD_04 - enter low pwr mode
CMD_05 - return to normal mode
*/
#endif // COMMANDS_H