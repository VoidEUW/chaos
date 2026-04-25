// bin/cat.c — Datei-Übersicht

#include "../../include/vfs.h"
#include "../../include/ipc.h"
#include "../../include/scheduler.h"
#include "../../include/string.h"
#include "../../include/vga.h"
#include "../../include/process.h"
#include "../../include/shell.h"
#include "../../include/path.h"

void cat_main(void)
{
    int vfs_pid = process_find_by_name("vfs");
    if (vfs_pid < 0)
    {
        vga_puts("VFS nicht gefunden\n");
        return;
    }

    // BUG: es werden directories auch wie bei ls analysiert, dabei entstehen komische Effekte
    vfs_request_t req;
    path_normalize(proc_arg, req.path, sizeof(req.path));

    ipc_send(vfs_pid, VFS_READ, &req, sizeof(req));

    // Warten bis VFS-Server antwortet
    char buf[4096];
    uint32_t buf_len = sizeof(buf);
    uint32_t sender;
    uint32_t type;

    while (ipc_receive(&sender, &type, buf, &buf_len) != 0)
    {
        scheduler_yield(); // CPU abgeben → VFS-Server läuft → antwortet
    }

    vga_puts(buf);
    vga_putchar('\n');
    return;
}