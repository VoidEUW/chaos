// lib/ulib.c

#include "../include/ulib.h"
#include "../include/ipc.h"
#include "../include/process.h"
#include "../../include/vfs.h"

ssize_t write(int fildes, const void *buf, uint32_t nbyte)
{
    if (fildes == STDOUT || fildes == STDERR)
    {
        vga_puts((const char *)buf);
        return (ssize_t)nbyte; // alle Bytes "geschrieben"
    }
    int pid_vfs = process_find_by_name("vfs");
    ipc_send(pid_vfs, VFS_WRITE, buf, nbyte);
    // Datei-FDs kommen später mit FD-Tabelle
    return -1;
}

open(const char *path, int flags)
{
}

void exit(int code)
{
    (void)code; // Exit-Code später mit FD-Tabelle
    process_stop(scheduler_current_pid());
}

int wait_pid(int pid)
{
    process_wait(pid);
    return pid;
}