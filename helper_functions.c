#include "shell.h"



struct command_structure *tokenizer(struct command_structure *command, char *user_input) {
    char *token;
    int i = 0;

    for (int j = 0; j < MAX_ARGS; j++)
        command->args[j] = NULL;

    command->name = NULL;


    token = strtok(user_input, " ");

    while (token != NULL) {
        command->args[i] = strdup(token);

        if (i == 0)
            command->name = strdup(token);

        token = strtok(NULL, " ");
        i++;
    }

    command->args[i] = NULL;

    return command;
}

// built-in functions
int buildIn_cd(char **args) {
    if (args[1] == NULL) {
        printf("Missing argument after command");
        return 1;
    }

    if (chdir(args[1]) != 0)
        perror("cd");

    return 0;
}
int buildIn_exit(char **args) {
    exit(0);
}
int buildIn_pwd(char **args) {
   char cwd[BUFFER_SIZE];

    if (getcwd(cwd, BUFFER_SIZE) != NULL) {
        printf("%s\n", cwd);
    } else {
        perror("pwd");
    }

    return 0;
}
int buildIn_echo(char **args) {
    int i = 1;

    while (args[i]) {
        printf("%s ", args[i]);
        i++;
    }

    printf("\n");
    return 0;

}
int buildIn_env(char **args) {
    int i = 0;
    while (environ[i]) {
        printf("%s\n", environ[i]);
        i++;
    }

    return 0;
}


int execute_builtIn(struct command_structure *command) {
    int i = 0;

    while (major_functions[i].name != NULL) {
        if (strcmp(command->name, major_functions[i].name) == 0) {
            major_functions[i].func(command->args);
            return 1;
        }
        i++;
    }

    return 0;
}

struct command_splitter *index_splitter(struct command_structure *command, int index) {
    struct command_splitter *splitter = malloc(sizeof(struct command_splitter));
    splitter->left = NULL;
    splitter->right = NULL;

    command->args[index] = NULL;

    splitter->left = command->args;
    splitter->right = &command->args[index + 1];

    return splitter;


}

void execute_pipe(struct command_structure *command, int pipe_index) {
    struct command_splitter *split = index_splitter(command, pipe_index);
    char **left = split->left;
    char **right = split->right;
    int fd[2];

    pipe(fd);
    pid_t pid1, pid2;


    pid1 = fork();

    if (pid1 == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execvp(left[0], left);
        perror("execvp left");
        exit(1);
    }

    pid2 = fork();

    if (pid2 == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);
        execvp(right[0], right);
        perror("execvp right");
        exit(1);
    }

    close(fd[0]);
    close(fd[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    free(split);

}

void execute_redirect_output(struct command_structure *command, int index) {
    pid_t pid = fork();

    if (pid == 0) {
        int fd = open(
            command->args[index + 1],
            O_WRONLY | O_CREAT | O_TRUNC, // Flags -> the file above is write-only, we create it if it doesn't exist, truncate it to make sure its empty
            0644 // permissions -> if a new file is created 6 (2 + 4) ->(Owner) => read and write operations, (Group) 4 -> read only, (Others) 4 => read only
            );

        dup2(fd, STDOUT_FILENO);
        close(fd);

        command->args[index] = NULL;

        execvp(command->name, command->args);
        perror("error output execvp");
        exit(1);
    }

    waitpid(pid, NULL, 0);

}

void execute_redirect_input(struct command_structure *command, int index) {
    pid_t pid;

    pid = fork();

    if (pid == 0) {
        int fd = open(command->args[index + 1], O_RDONLY);

        dup2(fd, STDIN_FILENO);
        close(fd);

        command->args[index] = NULL;

        execvp(command->name, command->args);
        perror("execvp input");
    }

    waitpid(pid, NULL, 0);
}

void execute_redirect_append(struct command_structure *command, int index) {
    pid_t pid;

    pid = fork();

    if (pid == 0) {
        int fd = open(
            command->args[index + 1],
            O_WRONLY | O_CREAT | O_APPEND,
            0644
            );
        dup2(fd, STDOUT_FILENO);
        close(fd);

        command->args[index] = NULL;

        execvp(command->name, command->args);
        perror("execvp append");
        exit(1);
    }

    waitpid(pid, NULL, 0);
}

int is_background(char **args) {
    int i = 0;

    while (args[i] != NULL)
        i++;

    if (i > 0 && strcmp(args[i - 1], "&") == 0) {
        args[i - 1] =  NULL;
        return 1;
    }

    return 0;
}

void signal_handler(int sig) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

void sigint_handler(int sig)
{
    write(STDOUT_FILENO, "\n", 1);
    rl_cleanup_after_signal();
    _exit(0);
}

void free_command(struct command_structure *command) {
    if (!command) return;

    // free args
    for (int i = 0; i < MAX_ARGS; i++) {
        if (command->args[i]) {
            free(command->args[i]);
            command->args[i] = NULL;
        }
    }

    // free name
    if (command->name) {
        free(command->name);
        command->name = NULL;
    }

    free(command);
}