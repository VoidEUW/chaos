// sbin/vfs.c - Virtual File System client.

#include "kernel/ipc.h"
#include "kernel/scheduler.h"
#include "kernel/process.h"
#include "drivers/vga.h"
#include "lib/vfs.h"
#include "lib/string.h"
#include "lib/ulib.h"

static vfs_node_t nodes[MAX_NODES];
static uint32_t node_count = 0;

void vfs_init(void)
{
    vfs_mkdir("/");
    vfs_mkdir("/bin");
    vfs_mkdir("/sbin");
    vfs_mkdir("/root");
    vfs_mkdir("/system");
    vfs_mkdir("/etc");
    vfs_create("/test.txt", false);
    vfs_write("/test.txt", (uint8_t *)"Hello, World!\0", 13);
}

void vfs_server(void)
{
    vfs_init(); // Filesystem initialisieren

    while (1)
    {

        uint32_t sender_pid;
        uint32_t type;
        vfs_request_t req;
        uint32_t len = sizeof(req);

        if (ipc_receive(&sender_pid, &type, &req, &len) == 0)
        {

            switch (type)
            {
            case VFS_LIST:
                vfs_handle_list(sender_pid, &req);
                break;
            case VFS_CREATE:
                vfs_handle_create(sender_pid, &req);
                break;
            case VFS_MKDIR:
                vfs_handle_mkdir(sender_pid, &req);
                break;
            case VFS_READ:
                vfs_handle_read(sender_pid, &req);
                break;
            case VFS_WRITE:
                vfs_handle_write(sender_pid, &req);
                break;
            case VFS_COPY:
                vfs_handle_copy(sender_pid, &req);
                break;
            case VFS_MOVE:
                vfs_handle_move(sender_pid, &req);
                break;
            case VFS_DELETE:
                vfs_handle_delete(sender_pid, &req);
                break;
            case VFS_CHDIR:
                vfs_handle_chdir(sender_pid, &req);
                break;
            case VFS_GETCWD:
                vfs_handle_getcwd(sender_pid, &req);
                break;
            }
        }
        scheduler_yield();
    }
}

int vfs_chdir(uint32_t pid, const char *path)
{
    for (uint32_t i = 0; i < node_count; i++)
    {
        if (strcmp(nodes[i].path, path) == 0 && nodes[i].is_dir)
        {
            for (int j = 0; j < MAX_PROCESSES; j++)
            {
                if (processes[j].pid == (int)pid)
                {
                    strncpy(processes[j].cwd, path, sizeof(processes[j].cwd));
                    return 0;
                }
            }
        }
    }
    return -1;
}

const char *vfs_getcwd(uint32_t pid)
{
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        if (processes[i].pid == (int)pid)
            return processes[i].cwd;
    }
    return "/";
}

void vfs_read(const char *path, uint8_t *buffer, uint32_t *len)
{
    // Noch nicht implementiert
    for (uint32_t i = 0; i < node_count; i++)
    {
        if (strcmp(nodes[i].path, path) == 0 && !nodes[i].is_dir)
        {
            uint32_t copy_len = nodes[i].size < *len ? nodes[i].size : *len;
            memcpy(buffer, nodes[i].data, copy_len);
            *len = copy_len;
            return;
        }
    }
}

void vfs_write(const char *path, const uint8_t *data, uint32_t len)
{
    // Erst suchen
    for (uint32_t i = 0; i < node_count; i++)
    {
        if (strcmp(nodes[i].path, path) == 0 && !nodes[i].is_dir)
        {
            uint32_t copy_len = len < sizeof(nodes[i].data) ? len : sizeof(nodes[i].data);
            memcpy(nodes[i].data, data, copy_len);
            nodes[i].size = copy_len;
            return;
        }
    }
    // Nicht gefunden → erstellen und dann schreiben
    vfs_create(path, false);
    vfs_write(path, data, len); // rekursiv — jetzt existiert sie
}

void vfs_copy(const char *src, const char *dest)
{
    for (uint32_t i = 0; i < node_count; i++)
    {
        if (strcmp(nodes[i].path, src) == 0 && !nodes[i].is_dir)
        {
            vfs_write(dest, nodes[i].data, nodes[i].size);
            return;
        }
    }
}

void vfs_move(const char *src, const char *dest)
{
    vfs_copy(src, dest);
    vfs_delete(src);
}

void vfs_delete(const char *path)
{
    // Prüfen ob Verzeichnis Kinder hat
    uint32_t path_len = strlen(path);
    for (uint32_t i = 0; i < node_count; i++)
    {
        if (strncmp(nodes[i].path, path, path_len) == 0 &&
            nodes[i].path[path_len] == '/')
            return; // Verzeichnis nicht leer
    }

    for (uint32_t i = 0; i < node_count; i++)
    {
        if (strcmp(nodes[i].path, path) == 0)
        {
            nodes[i] = nodes[node_count - 1];
            node_count--;
            return;
        }
    }
}

void vfs_list(const char *path, char *buffer, uint32_t *len)
{
    uint32_t pos = 0;
    for (uint32_t i = 0; i < node_count; i++)
    {
        uint32_t path_len = strlen(path);

        if (strcmp(path, "/") == 0)
        {
            // Für Root: direkte Kinder haben genau einen '/' im Pfad
            if (strchr(nodes[i].path + 1, '/') != NULL)
                continue;
            if (nodes[i].path[0] != '/')
                continue;
        }
        else
        {
            if (strncmp(nodes[i].path, path, path_len) != 0)
                continue;
            const char *rest = nodes[i].path + path_len;
            if (*rest != '/')
                continue;
            if (strchr(rest + 1, '/') != NULL)
                continue;
        }
        uint32_t name_len = strlen(nodes[i].name);
        if (name_len == 0)
            continue; // ← Root-Node überspringen
        strncpy(buffer + pos, nodes[i].name, name_len);
        pos += name_len;
        buffer[pos++] = '\n';
    }
    buffer[pos] = '\0';
    *len = pos;
}

void vfs_create(const char *path, bool is_dir)
{
    if (node_count >= MAX_NODES)
        return; // Maximalanzahl erreicht
    vfs_node_t *node = &nodes[node_count++];
    strncpy(node->name, strrchr(path, '/') + 1, sizeof(node->name) - 1);
    strncpy(node->path, path, sizeof(node->path) - 1);
    node->is_dir = is_dir;
    node->size = 0;
}

void vfs_mkdir(const char *path)
{
    return vfs_create(path, true);
}

void vfs_response(uint32_t receiver_pid, const void *data, uint32_t len)
{
    ipc_send(receiver_pid, VFS_RESPONSE, (void *)data, len);
}

void vfs_handle_list(uint32_t sender_pid, vfs_request_t *req)
{
    char buf[IPC_BUF_SIZE];
    uint32_t len = sizeof(buf);
    vfs_list(req->path, buf, &len);
    vfs_response(sender_pid, buf, len);
}

void vfs_handle_create(uint32_t sender_pid, vfs_request_t *req)
{
    vfs_create(req->path, false);
    vfs_response(sender_pid, "OK", 2);
}

void vfs_handle_mkdir(uint32_t sender_pid, vfs_request_t *req)
{
    vfs_mkdir(req->path);
    vfs_response(sender_pid, "OK", 2);
}

void vfs_handle_read(uint32_t sender_pid, vfs_request_t *req)
{
    uint8_t buf[4096];
    uint32_t len = sizeof(buf);
    vfs_read(req->path, buf, &len);
    vfs_response(sender_pid, buf, len);
}

void vfs_handle_write(uint32_t sender_pid, vfs_request_t *req)
{
    vfs_write(req->path, req->payload, req->payload_len);
    vfs_response(sender_pid, "OK", 2);
}

void vfs_handle_delete(uint32_t sender_pid, vfs_request_t *req)
{
    vfs_delete(req->path);
    vfs_response(sender_pid, "OK", 2);
}

void vfs_handle_copy(uint32_t sender_pid, vfs_request_t *req)
{
    vfs_copy(req->path, (char *)req->payload);
    vfs_response(sender_pid, "OK", 2);
}

void vfs_handle_move(uint32_t sender_pid, vfs_request_t *req)
{
    vfs_move(req->path, (char *)req->payload);
    vfs_response(sender_pid, "OK", 2);
}

void vfs_handle_chdir(uint32_t sender_pid, vfs_request_t *req)
{
    if (vfs_chdir(sender_pid, req->path) == 0)
        vfs_response(sender_pid, "OK", 2);
    else
        vfs_response(sender_pid, "ERR", 3);
}

void vfs_handle_getcwd(uint32_t sender_pid, vfs_request_t *req)
{
    const char *cwd = vfs_getcwd(sender_pid);
    vfs_response(sender_pid, cwd, strlen(cwd));
}