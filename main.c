#include "shell.h"


int main() {
    char prompt[BUFFER_SIZE];
    struct osInfo user;
    struct command_structure *command = malloc(sizeof(struct command_structure));
    command->args = malloc(sizeof(char *) * MAX_ARGS);
    command->name = NULL;


    // signals for shell
    signal(SIGCHLD, signal_handler);
    signal(SIGINT, SIG_IGN);

    while (1) {
        // shell basic info
        build_initial_prompt(&user, prompt);

        // get user command
        command  = read_user_input(command, prompt);

        // execute command
        handle_execution(command);
    }

    return 0;
}