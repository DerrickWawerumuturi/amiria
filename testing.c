#include "shell.h"


#if defined(_WIN32)
    #include <windows.h>
#else
    #include <limits.h>
    #include <unistd.h>
    #include <pwd.h>
    #include <string.h>
    #include <stdio.h>
#endif


void home_prompt(char *username, char *home_dir, char *current_dir) {
    #if defined(_WIN32)
        DWORD size = UNLEN + 1;
        GetUserName(username, size);
        GetCurrentDirectory(MAX_PATH, current_dir);

    #else
        struct passwd *user_details = getpwuid(getuid());
        strcpy(username, user_details->pw_name);
        strcpy(home_dir, user_details->pw_dir);
        getcwd(current_dir, PATH_MAX);

    #endif
}



// -> parser

void parser(struct command_structure *command, char *user_input) {
    command->name = NULL;
    char *token;
    int i = 0;

    user_input[strcmp(user_input, "\n")] = '\0';
    token = strtok(user_input, " ");

    while (token != NULL) {
        command->args[i] = token;

        if (i == 0)
            command->name = token;

        i++;
    }

    command->args[i] = NULL;

}

int cd(char **args) {
    if (args[1] == NULL)
        printf("No command after cd");
        exit(1);

    if (chdir(args[1]) != 1) {
        perror("cd");
    }
}


void pipeline(char **left, char **right) {
    int fd[2];
    pipe(fd);
    pid_t pid_1, pid_2;

    pid_1 = fork();

    // left side
    if (pid_1 == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        close(fd[0]);

        execvp(left[0], left);
        perror("execvp left");
        exit(1);
    }
}

int main() {
    char username[100];
    char home_dir[PATH_MAX];
    char current_dir[PATH_MAX];

    home_prompt(username, home_dir, current_dir);

    printf("%s:%s %s $\n", username, home_dir, current_dir);
}


void pipe_func(char **left, char **right) {
    int fd[2]; // -> we need to access the two file descriptors for standard input and for standard output
    pipe(fd);
    pid_t pid_1, pid_2;

    // fd[0] = reads(stdin) only but does write(stdout), so we need to shift the stdout to the fd[1]
    // fd[1] = writes(stdout) but does not read, so we need to remove the read access from here

    pid_1 = fork();

    if (pid_1 == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);

        execvp(left[0], left);
        perror("execvp left");
        exit(1);

    }

    pid_2 = fork();

    if (pid_2 == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);

        execvp(right[0], right);
        perror("execvp right");
        exit(1);

    }

    close(fd[0]);
    close(fd[1]);

    waitpid(pid_1, NULL, 0);
    waitpid(pid_2, NULL, 0);
}

void split_commands(struct command_structure *command,  int pipe_index) {
    args[pipe_index] = NULL;
    // ["ls", "-l", "| ", "mkdir" ,"new_dir", NULL] becomes ["ls", "-l",  NULL, "mkdir" ,"new_dir", NULL]
    char **left;
    char **right;

    left  = command->args;
    right = &command->args[pipe_index + 1];
    // reason for & is since we use the [], it means we are accessing the value itself(like an array), so we use & to point to the address

    pipe_func(left, right);
}

void split_pipe_commands(struct command_structure *command) {
    int i = 0;

    while (command->args != NULL) {
        if (strcmp(command->args[i], "|") == 0) {
            split_commands(command, i);
        }
        i++;
    }

    executioner(command);

}

void read_my_user_input(struct command_structure *command, char *prompt) {
    char *user_input;

    user_input = readline(prompt);


}

