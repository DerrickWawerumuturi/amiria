#include "shell.h"

struct builtIn_functions major_functions[] = {
    {"cd", buildIn_cd},
    {"exit", buildIn_exit},
    {"echo", buildIn_echo},
    {"pwd", buildIn_pwd},
    {"env", buildIn_env},
    {"docs", builtin_docs},
    {"help", builtin_docs},

    {NULL, NULL}
};

struct custom_commands list_of_commands[] = {
    {"home", "cd ~"},
    {"back", "cd .."},
    {"prev", "cd -"},
    {"list", "ls"},
    {"listall", "ls -a"},
    {"longlist", "ls -l"},
    {"tree", "ls -R"},
    {"createfile", "touch"},
    {"createdir", "mkdir"},
    {"remove", "rm"},
    {"removefile", "rm -f"},
    {"removedir", "rm -r"},
    {"copy", "cp"},
    {"move", "mv"},
    {"show", "cat"},
    {"head", "head"},
    {"tail", "tail"},
    {"view", "less"},
    {"clear", "clear"},
    {"where", "pwd"},
    {"whoami", "whoami"},
    {"time", "date"},
    {"findfile", "find"},
    {"search", "grep"},
    {NULL, NULL}
};

