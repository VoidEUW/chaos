// lib/ulib.c

#include "../include/kernel/ipc.h"
#include "../include/kernel/process.h"
#include "../include/kernel/scheduler.h"
#include "../include/drivers/vga.h"
#include "../include/lib/vfs.h"
#include "../include/lib/ulib.h"
#include "../include/lib/path.h"
#include "../include/lib/string.h"

ssize_t write(int fildes, const void *buf, uint32_t nbyte)
{
    if (fildes == STDOUT || fildes == STDERR)
    {
        // TODO: Race Condition
        __asm__ volatile("cli");
        vga_puts((const char *)buf);
        __asm__ volatile("sti");
        return (ssize_t)nbyte; // alle Bytes "geschrieben"
    }
    int pid_vfs = process_find_by_name("vfs");
    ipc_send(pid_vfs, VFS_WRITE, buf, nbyte);
    // Datei-FDs kommen später mit FD-Tabelle
    return -1;
}

int open(const char *path, int flags)
{
    int pid_vfs = process_find_by_name("vfs");
    ipc_send(pid_vfs, VFS_READ, (void *)path, flags);
    return -1; // Datei-FDs kommen später
}

int close(int fd)
{
    return -1; // Datei-FDs kommen später
}

void exit(int code)
{
    (void)code; // Exit-Code später mit FD-Tabelle
    process_stop(scheduler_current_pid());
}

int waitpid(int pid)
{
    process_wait(pid);
    return pid;
}

char *realpath(const char *path, char *out)
{
    path_normalize(path, out, 256);
    return out;
}

int find_server(const char *name)
{
    return process_find_by_name(name);
}

int ipc_call(int pid, uint32_t type, void *req, void *out, uint32_t *len)
{
    ipc_send(pid, type, req, sizeof(vfs_request_t));
    while (ipc_receive(NULL, NULL, out, len) != 0)
        scheduler_yield();
    return 0;
}