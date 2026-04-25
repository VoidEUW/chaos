// Include/vfs.h - Virtual File System.

#pragma once

#include "types.h"

#define MAX_NODES 64

typedef enum
{
    VFS_READ,
    VFS_WRITE,
    VFS_COPY,
    VFS_MOVE,
    VFS_DELETE,
    VFS_LIST,
    VFS_CREATE,
    VFS_MKDIR,
    VFS_RESPONSE, // ← Antwort vom Server
} vfs_msg_type_t;

typedef struct
{
    char name[64];      // Dateiname
    char path[256];     // voller Pfad
    uint8_t is_dir;     // Datei oder Verzeichnis?
    uint32_t size;      // Größe in Bytes
    uint8_t data[4096]; // Inhalt (nur für Dateien)
} vfs_node_t;

typedef struct
{
    char path[256];       // Ziel-Pfad
    uint8_t payload[256]; // Inhalt beim Schreiben
    uint32_t payload_len;
} vfs_request_t;

void vfs_init(void);
void vfs_server(void);
void vfs_create(const char *path, bool is_dir);
void vfs_mkdir(const char *path);
void vfs_chdir(const char *path);
void vfs_write(const char *path, const uint8_t *data, uint32_t len);
void vfs_read(const char *path, uint8_t *buffer, uint32_t *len);
void vfs_copy(const char *src, const char *dest);
void vfs_move(const char *src, const char *dest);
void vfs_delete(const char *path);
void vfs_list(const char *path, char *out_buf, uint32_t *out_len);
const char *vfs_getcwd(void);

void vfs_response(uint32_t receiver_pid, const void *data, uint32_t len);

void vfs_handle_list(uint32_t sender_pid, vfs_request_t *req);
void vfs_handle_create(uint32_t sender_pid, vfs_request_t *req);
void vfs_handle_mkdir(uint32_t sender_pid, vfs_request_t *req);
void vfs_handle_read(uint32_t sender_pid, vfs_request_t *req);
void vfs_handle_write(uint32_t sender_pid, vfs_request_t *req);
void vfs_handle_copy(uint32_t sender_pid, vfs_request_t *req);
void vfs_handle_move(uint32_t sender_pid, vfs_request_t *req);
void vfs_handle_delete(uint32_t sender_pid, vfs_request_t *req);