#include "shell.h"
#include "shell.h"

#if defined(_WIN32)
    #include <windows.h>
    #include <lmcons.h>
#else
    #include <unistd.h>
    #include <pwd.h>
    #include <limits.h>
#endif




/**
 * @brief initializes the prompt for shell
 * It is the first thing a user sees after launching the shell system
 * @params:
 *          -> username: system username
 *          -> current_dir: users current directory
 *          -> main_dir: user's home directory
 *          -> prompt_symbol: symbol to signify prompt, or end of user's details
 * @return : None
 */
void build_initial_prompt(struct osInfo *userInfo, char *prompt) {
    #if defined(_WIN32)
        DWORD size = UNLEN + 1;
        GETUSERNAME(username, size);
        GetCurrentDirectory(MAX_PATH, current_dir);
    #else
        struct passwd *user = getpwuid(getuid());
        strcpy(userInfo->username, user->pw_name);
        strcpy(userInfo->home_dir, user->pw_dir);
        getcwd(userInfo->current_dir, PATH_MAX);
    #endif

    char *current_dir_name = strrchr(userInfo->current_dir, '/') + 1;
    char *home_dir_name = strrchr(userInfo->home_dir, '/') + 1;
    char *current_username = userInfo->username;

    snprintf(prompt, BUFFER_SIZE, "[%s]: %s (%s) ⍚ ",
            home_dir_name,
            current_dir_name,
            current_username);

}

struct command_structure *read_user_input(struct command_structure *command, char *prompt) {
    char *user_input;

    user_input = readline(prompt);

    if (user_input == NULL)
    {
        printf("\n");
        exit(0);
    }

    if (*user_input) {
        add_history(user_input);
    }

    command = tokenizer(command, user_input);

    return command;

}

void handle_execution(struct command_structure *command) {
    int i = 0;

    while (command->args[i] != NULL) {
        // pipe execution
        if (strcmp(command->args[i], "|") == 0) {
            execute_pipe(command, i);
            return;
        }

        if (strcmp(command->args[i], ">") == 0) {
            execute_redirect_output(command, i);
            return;
        }

        if (strcmp(command->args[i], "<") == 0) {
            execute_redirect_input(command, i);
            return;
        }

        if (strcmp(command->args[i], ">>") == 0) {
            execute_redirect_append(command, i);
        }



        i++;
    }

    executioner(command);

}

void executioner(struct command_structure *command) {
    pid_t pid;
    int background = is_background(command->args);

    if (command->name == NULL) {
        return;
    }

    check_custom_input(command);

    if (execute_builtIn(command)) {
        return;
    }

    pid = fork();

    if (pid == 0) {
        signal(SIGINT, SIG_DFL);


        execvp(command->name, command->args);
        perror("Error executing commmand");
        exit(1);
    }

    if (!background) {
        waitpid(pid, NULL, 0);
    } else {
        printf("[background pid %d]\n", pid);
    }
}


