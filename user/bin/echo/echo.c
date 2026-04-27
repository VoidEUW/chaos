// echo/echo.c

#include "lib/ulib.h"
#include "lib/string.h"
#include "echo.h"

void echo_main(void)
{
    write(STDOUT, proc_arg, strlen(proc_arg));
    write(STDOUT, "\n", 1);
}