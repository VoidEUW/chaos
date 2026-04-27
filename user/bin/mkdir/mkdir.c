// bin/mkdir.c — Erstellung von Verzeichnissen

#include "lib/ulib.h"
#include "lib/vfs.h"
#include "lib/string.h"
#include "mkdir.h"

void mkdir_main(void)
{
    int vfs_pid = find_server("vfs");
    if (vfs_pid < 0)
    {
        write(STDERR, "VFS nicht gefunden\n", 19);
        return;
    }

    vfs_request_t req;
    realpath(proc_arg, req.path);

    // Warten bis VFS-Server antwortet
    char *buf = malloc(4096);
    uint32_t len = sizeof(buf);
    ipc_call(vfs_pid, VFS_MKDIR, &req, buf, &len);

    write(STDOUT, proc_arg, strlen(proc_arg));
    write(STDOUT, "\n", 1);
    free(buf);
}