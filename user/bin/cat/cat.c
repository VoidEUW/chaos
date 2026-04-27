// bin/cat.c — Datei-Übersicht

#include "lib/ulib.h"
#include "lib/vfs.h"

void cat_main(void)
{
    int vfs_pid = find_server("vfs");
    if (vfs_pid < 0)
    {
        write(STDERR, "VFS nicht gefunden\n", 19);
        return;
    }

    vfs_request_t req;
    realpath(proc_arg, req.path);

    char *buf = malloc(4096);
    uint32_t len = 4096;
    ipc_call(vfs_pid, VFS_READ, &req, buf, &len);

    write(STDOUT, buf, len);
    write(STDOUT, "\n", 1);
    free(buf);
}