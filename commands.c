#include "commands.h"
#include <stdio.h>
#include <string.h>

int receive_command(char *command, unsigned int size) {
    // Simulate receiving a command from an external source
    if (command == NULL || size < 2) {
    return 0;
}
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