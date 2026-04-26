// bin/cat.c — Datei-Übersicht

#include "../../include/lib/ulib.h"
#include "../../include/lib/vfs.h"

void cat_main(void) {
    int vfs_pid = find_server("vfs");
    if (vfs_pid < 0) {
        write(STDERR, "VFS nicht gefunden\n", 19);
        return;
    }

    // BUG: es werden directories auch wie bei ls analysiert, dabei entstehen komische Effekte
    vfs_request_t req;
    realpath(proc_arg, req.path);

    char buf[IPC_BUF_SIZE];
    uint32_t len = sizeof(buf);
    ipc_call(vfs_pid, VFS_READ, &req, buf, &len);

    write(STDOUT, buf, len);
    write(STDOUT, "\n", 1);
}