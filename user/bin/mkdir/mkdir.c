// bin/mkdir.c — Erstellung von Verzeichnissen

#include "../../include/mkdir.h"
#include "../../include/vfs.h"
#include "../../include/ipc.h"
#include "../../include/scheduler.h"
#include "../../include/string.h"
#include "../../include/vga.h"
#include "../../include/process.h"
#include "../../include/shell.h"

void mkdir_main(void)
{
    int vfs_pid = process_find_by_name("vfs");
    if (vfs_pid < 0)
    {
        vga_puts("VFS nicht gefunden\n");
        return;
    }

    vfs_request_t req;
    strncpy(req.path, proc_arg, sizeof(req.path));
    ipc_send(vfs_pid, VFS_MKDIR, &req, sizeof(req));

    // Warten bis VFS-Server antwortet
    char buf[512];
    uint32_t buf_len = sizeof(buf);
    uint32_t sender;
    uint32_t type;
    while (ipc_receive(&sender, &type, buf, &buf_len) != 0)
    {
        scheduler_yield(); // CPU abgeben → VFS-Server läuft → antwortet
    }
}