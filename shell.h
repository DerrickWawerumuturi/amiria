#ifndef SHELL_H
#define SHELL_H


// HEADERS
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // strcmp()
#include <unistd.h> // dup2(), close(), fork(), execvp()
#include <fcntl.h> // open()
#include <sys/syslimits.h>
#include <sys/utsname.h>
#include <signal.h>
#include <readline/readline.h> // readline library helps us read stdin better than fgets() -> has more commands
#include <readline/history.h>

// DEFINITIONS
#define USERNAME 50
#define REP0_LEN 100
#define MAX_ARGS 64
#define BUFFER_SIZE 1024
#define BUILT_IN_LEN 20

// EXTERNS
extern char **environ;

// STRUCTURES

struct osInfo {
    char username[USERNAME];
    char home_dir[PATH_MAX];
    char current_dir[REP0_LEN];
};

struct command_structure {
    char *name;
    char *args[MAX_ARGS];
};

struct builtIn_functions {
    char *name;
    int (* func) (char **args);
};

struct command_splitter {
    char **left;
    char **right;
};

struct custom_commands {
    char *custom_name;
    char *defined_name;
};

// FUNCTIONS

// helper functions
int buildIn_cd(char **args);
int buildIn_exit(char **args);
int buildIn_pwd(char **args);
int buildIn_echo(char **args);
int buildIn_env(char **args);
void signal_handler(int sig);
void sigint_handler(int sig);
int is_background(char **args);
int execute_builtIn(struct command_structure *command);
struct command_splitter *index_splitter(struct command_structure *command, int index);
void free_command(struct command_structure *command);

// custom functions
void check_custom_input(struct command_structure *command);
extern  struct custom_commands list_of_commands[];
extern  struct builtIn_functions major_functions[];
int builtin_docs(char **args);

// main functions
void build_initial_prompt(struct osInfo *userInfo, char *prompt);
struct command_structure *read_user_input(struct  command_structure *command, char *prompt);
struct command_structure *tokenizer(struct command_structure *command, char *user_input);
void handle_execution(struct command_structure *command);
void execute_pipe(struct command_structure *command, int pipe_index);
void execute_redirect_input(struct command_structure *command, int index);
void execute_redirect_output(struct command_structure *command_structure, int index);
void execute_redirect_append(struct command_structure *command, int index);
void executioner(struct command_structure *command);


#endif
