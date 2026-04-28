// shell/shell.h — Shell-Funktionen

#pragma once

#define CMD_MAX 80
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 64

typedef enum
{
    TOKEN_WORD,            // normales Wort (Befehl, Argument)
    TOKEN_REDIRECT_OUT,    // >
    TOKEN_REDIRECT_APPEND, // >>
    TOKEN_PIPE,            // |
    TOKEN_REDIRECT_IN,     //
} token_type_t;

typedef struct
{
    token_type_t type;
    char value[MAX_TOKEN_LEN];
} token_t;

typedef struct
{
    char command[MAX_TOKEN_LEN];         // erster WORD Token
    char args[MAX_TOKEN_LEN];            // alle WORD Tokens danach
    token_type_t redirect_type;          // TOKEN_REDIRECT_OUT, APPEND, oder PIPE
    char redirect_target[MAX_TOKEN_LEN]; // Ziel nach dem Operator
} parsed_cmd_t;

typedef struct
{
    const char *name;
    void (*fn)(void);
    int as_process; // 1 = process_create, 0 = direkt aufrufen
    int has_arg;
} command_t;

extern char proc_arg[256];
extern command_t commands[];

void shell(void);
void shell_run_command(const char *cmd);
int tokenize(const char *cmd, token_t *tokens);
parsed_cmd_t parse(token_t* tokens, int count);