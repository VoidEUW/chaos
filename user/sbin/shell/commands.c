// shell/commands.c

#include "../../bin/ls/ls.h"
#include "../../bin/cat/cat.h"
#include "../../bin/touch/touch.h"
#include "../../bin/mkdir/mkdir.h"
#include "../../bin/cd/cd.h"
#include "../../bin/echo/echo.h"
#include "../../bin/rm/rm.h"
#include "lib/ulib.h"
#include "shell.h"

command_t commands[] = {
    {"ls", ls_main, 1, 0},
    {"cat", cat_main, 1, 1},
    {"touch", touch_main, 1, 1},
    {"mkdir", mkdir_main, 1, 1},
    {"shutdown", shutdown, 0, 0},
    {"clear", clear, 0, 0},
    {"ps", ps, 0, 0},
    {"cd", cd_main, 0, 1},
    {"echo", echo_main, 1, 1},
    { "rm", rm_main, 1, 1 },
    {NULL, NULL, 0, 0}};