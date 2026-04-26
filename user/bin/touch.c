// bin/touch.c — Datei anlegen

#include "../../include/ulib.h"
#include "../../include/vfs.h"
#include "../../include/string.h"

void touch_main(void)
{
    int vfs_pid = find_server("vfs");
    if (vfs_pid < 0)
    {
        write(STDOUT, "VFS nicht gefunden\n", 19);
        return;
    }

    vfs_request_t req;
    realpath(proc_arg, req.path);

    char buf[IPC_BUF_SIZE];
    uint32_t len = sizeof(buf);

    ipc_call(vfs_pid, VFS_CREATE, &req, buf, &len);

    write(STDOUT, proc_arg, strlen(proc_arg));
    write(STDOUT, "\n", 1);
}