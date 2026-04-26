// Include/ipc.h - Inter-process communication.

#pragma once

#include "../lib/types.h"

#define IPC_QUEUE_SIZE 16
#define IPC_DATA_SIZE  230

typedef struct
{
    uint32_t sender_pid;
    uint32_t receiver_pid;
    uint32_t type;
    uint32_t len;
    uint8_t data[IPC_DATA_SIZE];
} message_t;

typedef struct
{
    message_t messages[IPC_QUEUE_SIZE];
    uint32_t read;  // wo wird als nächstes gelesen
    uint32_t write; // wo wird als nächstes geschrieben
    uint32_t count; // wie viele Nachrichten drin
} message_queue_t;

int ipc_send(uint32_t receiver_pid, uint32_t type, void *data, uint32_t len);
int ipc_receive(uint32_t *sender_pid, uint32_t *type, void *buf, uint32_t *len);