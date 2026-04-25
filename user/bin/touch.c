// bin/touch.c — Datei anlegen

#include "../../include/touch.h"
#include "../../include/vfs.h"
#include "../../include/ipc.h"
#include "../../include/scheduler.h"
#include "../../include/string.h"
#include "../../include/vga.h"
#include "../../include/process.h"
#include "../../include/shell.h"
#include "../../include/vga.h"
#include "../../include/path.h"

void touch_main(void)
{
    int vfs_pid = process_find_by_name("vfs");
    if (vfs_pid < 0)
    {
        vga_puts("VFS nicht gefunden\n");
        return;
    }

    vfs_request_t req;
    path_normalize(proc_arg, req.path, sizeof(req.path));

    // Warten bis VFS-Server antwortet
    char buf[512];
    uint32_t buf_len = sizeof(buf);
    uint32_t sender;
    uint32_t type;
    
    ipc_send(vfs_pid, VFS_CREATE, &req, sizeof(req));
    while (ipc_receive(&sender, &type, buf, &buf_len) != 0)
    {
        scheduler_yield(); // CPU abgeben → VFS-Server läuft → antwortet
    }
    vga_puts(proc_arg);
    vga_printf("\n");
}