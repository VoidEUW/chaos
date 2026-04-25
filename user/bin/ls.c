// bin/ls.c — Liste der Dateien und Verzeichnis

#include "../../include/vfs.h"
#include "../../include/vga.h"
#include "../../include/ipc.h"
#include "../../include/process.h"
#include "../../include/string.h"
#include "../../include/scheduler.h"
#include "../../include/ls.h"

void ls_main(void)
{
    int vfs_pid = process_find_by_name("vfs");
    if (vfs_pid < 0)
    {
        vga_puts("VFS nicht gefunden\n");
        return;
    }

    vfs_request_t req;
    strncpy(req.path, "/", sizeof(req.path));
    ipc_send(vfs_pid, VFS_LIST, &req, sizeof(req));

    // Warten bis VFS-Server antwortet
    char buf[512];
    uint32_t buf_len = sizeof(buf);
    uint32_t sender;
    uint32_t type;
    
    while (ipc_receive(&sender, &type, buf, &buf_len) != 0)
    {
        scheduler_yield(); // CPU abgeben → VFS-Server läuft → antwortet
    }

    vga_puts(buf);
    return;
}