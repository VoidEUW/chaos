// shell/parser.c

#include "lib/ulib.h"
#include "lib/string.h"
#include "shell.h"

int tokenize(const char *cmd, token_t *tokens)
{
    int count = 0;
    int i = 0;

    while (cmd[i] != '\0' && count < MAX_TOKENS)
    {
        // Leerzeichen überspringen
        if (cmd[i] == ' ')
        {
            i++;
            continue;
        }

        // Operator erkennen
        if (cmd[i] == '>')
        {
            if (cmd[i + 1] == '>')
            {
                tokens[count].type = TOKEN_REDIRECT_APPEND;
                strncpy(tokens[count].value, ">>", MAX_TOKEN_LEN);
                count++;
                i += 2;
            }
            else
            {
                tokens[count].type = TOKEN_REDIRECT_OUT;
                strncpy(tokens[count].value, ">", MAX_TOKEN_LEN);
                count++;
                i++;
            }
            continue;
        }
        if (cmd[i] == '|')
        {
            tokens[count].type = TOKEN_PIPE;
            strncpy(tokens[count].value, "|", MAX_TOKEN_LEN);
            count++;
            i++;
            continue;
        }

        // Normales Wort lesen
        int j = 0;
        while (cmd[i] && cmd[i] != ' ' && cmd[i] != '>' &&
               cmd[i] != '|' && cmd[i] != '<' && j < MAX_TOKEN_LEN - 1)
        {
            tokens[count].value[j++] = cmd[i++];
        }
        tokens[count].value[j] = '\0';
        tokens[count].type = TOKEN_WORD;
        count++;
    }

    return count;
}

parsed_cmd_t parse(token_t *tokens, int count)
{
    parsed_cmd_t result;
    result.command[0] = '\0';
    result.args[0] = '\0';
    result.redirect_type = TOKEN_WORD; // kein Operator
    result.redirect_target[0] = '\0';

    for (int i = 0; i < count; i++)
    {
        if (tokens[i].type == TOKEN_WORD)
        {
            if (i == 0)
                strncpy(result.command, tokens[i].value, MAX_TOKEN_LEN);
            else
                strncpy(result.args, tokens[i].value, MAX_TOKEN_LEN);
        }
        else
        {
            // Operator gefunden
            result.redirect_type = tokens[i].type;
            // nächster Token ist das Ziel
            if (i + 1 < count && tokens[i + 1].type == TOKEN_WORD)
                strncpy(result.redirect_target, tokens[i + 1].value, MAX_TOKEN_LEN);
            break;
        }
    }
    return result;
}