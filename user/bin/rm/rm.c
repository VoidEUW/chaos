// rm/rm.c

#include "lib/ulib.h"
#include "lib/string.h"
#include "lib/vfs.h"
#include "rm.h"

void rm_main(void)
{
    int vfs_pid = find_server("vfs");
    if (vfs_pid < 0)
    {
        write(STDERR, "VFS nicht gefunden\n", 19);
        return;
    }

    vfs_request_t req;
    realpath(proc_arg, req.path);

    char *buf = malloc(IPC_BUF_SIZE);
    uint32_t len = IPC_BUF_SIZE;
    ipc_call(vfs_pid, VFS_DELETE, &req, buf, &len);

    write(STDOUT, buf, strlen(buf));
    write(STDOUT, "\n", 1);
    free(buf);
}