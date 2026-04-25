// bin/ls.c — Liste der Dateien und Verzeichnis

#include "../../include/ulib.h"
#include "../../include/vfs.h"
#include "../../include/vga.h"

void ls_main(void)
{
    int vfs_pid = find_server("vfs");
    if (vfs_pid < 0)
    {
        write(STDOUT, "VFS nicht gefunden\n", 19);
        return;
    }

    vfs_request_t req;
    realpath(proc_arg, req.path);

    // Warten bis VFS-Server antwortet
    char buf[512];
    uint32_t len = sizeof(buf);

    ipc_call(vfs_pid, VFS_LIST, &req, buf, &len);

    vga_printf("buf[0]=%d len=%u\n", buf[0], len);
    write(STDOUT, buf, len);
    return;
}