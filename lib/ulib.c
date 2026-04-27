// lib/ulib.c

#include "kernel/ipc.h"
#include "kernel/process.h"
#include "kernel/scheduler.h"
#include "kernel/shutdown.h"
#include "drivers/vga.h"
#include "drivers/keyboard.h"
#include "lib/vfs.h"
#include "lib/ulib.h"
#include "lib/path.h"
#include "lib/string.h"
#include "kernel/pmm.h"

ssize_t write(int fildes, const void *buf, uint32_t nbyte)
{
    if (fildes == STDOUT || fildes == STDERR)
    {
        __asm__ volatile("cli");
        for (uint32_t i = 0; i < nbyte; i++)
            vga_putchar(((const char *)buf)[i]);
        __asm__ volatile("sti");
        return (ssize_t)nbyte;
    }
    int pid_vfs = process_find_by_name("vfs");
    ipc_send(pid_vfs, VFS_WRITE, buf, nbyte);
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
    int ret = ipc_send(pid, type, req, sizeof(vfs_request_t));

    int tries = 0;
    while (ipc_receive(NULL, NULL, out, len) != 0)
    {
        scheduler_yield();
        if (++tries > 10000)
        {
            vga_puts("[ipc_call] timeout!\n");
            return -1;
        }
    }
    return 0;
}

void *malloc(uint32_t size)
{
    (void)size; // erstmal ignoriert — immer eine Seite
    return pmm_alloc_page();
}

void free(void *ptr)
{
    pmm_free_page(ptr);
}

void shutdown(void) { kernel_shutdown(); }
void clear(void) { vga_clear(); }
void ps(void) { scheduler_print_status(); }
char getchar(void)
{
    return keyboard_getchar();
}
void flush_input(void)
{
    while (keyboard_has_input())
        keyboard_getchar(); // Buffer leeren
}

char *getcwd(char *buf, uint32_t size)
{
    int vfs_pid = find_server("vfs");
    vfs_request_t req;
    req.path[0] = '\0';

    ipc_call(vfs_pid, VFS_GETCWD, &req, buf, &size);
    return buf;
}

int chdir(const char *path)
{
    int vfs_pid = find_server("vfs");
    vfs_request_t req;

    strncpy(req.path, path, sizeof(req.path));
    char buf[8];
    uint32_t len = sizeof(buf);

    ipc_call(vfs_pid, VFS_CHDIR, &req, buf, &len);
    return strcmp(buf, "OK") == 0 ? 0 : -1;
}