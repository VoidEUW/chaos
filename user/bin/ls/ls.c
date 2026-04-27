// bin/ls.c — Liste der Dateien und Verzeichnis

#include "lib/ulib.h"
#include "lib/string.h"
#include "lib/vfs.h"

void ls_main(void)
{
    int vfs_pid = find_server("vfs");
    if (vfs_pid < 0)
    {
        write(STDERR, "VFS nicht gefunden\n", 19);
        return;
    }

    vfs_request_t req;
    if (strlen(proc_arg) == 0)
    {
        // cwd des aktuellen Prozesses holen
        char *cwd = malloc(256);
        uint32_t cwd_len = sizeof(cwd);
        getcwd(cwd, cwd_len);
        strncpy(req.path, cwd, sizeof(req.path));
    }
    else
    {
        realpath(proc_arg, req.path);
    }

    char *buf = malloc(4096);
    uint32_t len = 4096;
    ipc_call(vfs_pid, VFS_LIST, &req, buf, &len);
    write(STDOUT, buf, len);
    free(buf);
}