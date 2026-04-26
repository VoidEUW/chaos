// Include/ipc.h - Inter-process communication.

#pragma once

#include "lib/types.h"

#define IPC_DATA_SIZE 256
#define MSG_POOL_SIZE 64

typedef struct
{
    uint32_t sender_pid;
    uint32_t receiver_pid;
    uint32_t type;
    uint32_t len;
    uint8_t data[256]; // kleine Daten: Pfade, Befehle
    uint32_t shm_addr; // 0 = kein Shared Memory
    uint32_t shm_len;
    bool used;
} message_t;

int ipc_send(uint32_t receiver_pid, uint32_t type, void *data, uint32_t len);
int ipc_receive(uint32_t *sender_pid, uint32_t *type, void *buf, uint32_t *len);
int ipc_send_shm(uint32_t receiver_pid, uint32_t type, void *shm, uint32_t len);