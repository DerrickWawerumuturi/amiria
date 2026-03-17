#include "shell.h"


void check_custom_input(struct command_structure *command) {

    int i = 0;

    while (list_of_commands[i].custom_name != NULL) {

        if (strcmp(command->name, list_of_commands[i].custom_name) == 0) {

            char new_input[BUFFER_SIZE] = {0};

            snprintf(new_input, sizeof(new_input), "%s",
                     list_of_commands[i].defined_name);

            for (int j = 1; command->args[j] != NULL; j++) {
                strncat(new_input, " ",
                        sizeof(new_input) - strlen(new_input) - 1);
                strncat(new_input, command->args[j],
                        sizeof(new_input) - strlen(new_input) - 1);
            }

            struct command_structure *custom_command =
                malloc(sizeof(struct command_structure));

            if (!custom_command) {
                perror("malloc failed");
                return;
            }

            custom_command->name = NULL;
            for (int k = 0; k < MAX_ARGS; k++) {
                custom_command->args[k] = NULL;
            }

            tokenizer(custom_command, new_input);

            if (command->name) {
                free(command->name);
            }

            command->name = strdup(custom_command->name);

            for (int k = 0; k < MAX_ARGS; k++) {
                if (command->args[k]) {
                    free(command->args[k]);
                    command->args[k] = NULL;
                }
            }

            for (int k = 0; custom_command->args[k] != NULL; k++) {
                command->args[k] = strdup(custom_command->args[k]);
            }

            free_command(custom_command);
            return;
        }

        i++;
    }
}

int builtin_docs(char **args) {
    printf("Hi there, welcome to amiria: \n");
    printf("\n");
    printf("I know you might be a bit lost so here are some commands and their equivalence to most terminals \n");

    printf("----------------\n");

    int i = 0;
    while (list_of_commands[i].custom_name != NULL) {
        printf("%-12s → %s\n",
               list_of_commands[i].custom_name,
               list_of_commands[i].defined_name);
        i++;
    }
    printf("----------------\n");

    return 1;
}