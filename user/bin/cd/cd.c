// cd/cd.c - Change Directory

#include "lib/ulib.h"
#include "lib/vfs.h"
#include "cd.h"

void cd_main(void)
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
    ipc_call(vfs_pid, VFS_CHDIR, &req, buf, &len);

    if (len >= 3 && buf[0] == 'E')
        write(STDERR, "cd: Verzeichnis nicht gefunden\n", 31);

    free(buf);
}