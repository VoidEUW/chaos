// kernel/ipc.c - Inter-process communication.

#include "kernel/ipc.h"
#include "kernel/process.h"
#include "lib/string.h"

static message_t msg_pool[MSG_POOL_SIZE];

void ipc_init(void)
{
    memset(msg_pool, 0, sizeof(msg_pool));
}

int ipc_send(uint32_t receiver_pid, uint32_t type, void *data, uint32_t len)
{
    // Freien Slot im Pool finden
    for (int i = 0; i < MSG_POOL_SIZE; i++)
    {
        if (!msg_pool[i].used)
        {
            msg_pool[i].used = true;
            msg_pool[i].sender_pid = processes[current_proc].pid;
            msg_pool[i].receiver_pid = receiver_pid;
            msg_pool[i].type = type;
            msg_pool[i].len = len < IPC_DATA_SIZE ? len : IPC_DATA_SIZE;
            memcpy(msg_pool[i].data, data, msg_pool[i].len);
            msg_pool[i].shm_addr = 0;
            msg_pool[i].shm_len = 0;
            return 0;
        }
    }
    return -1; // Pool voll
}

int ipc_receive(uint32_t *sender_pid, uint32_t *type, void *buf, uint32_t *len)
{
    uint32_t my_pid = processes[current_proc].pid;

    for (int i = 0; i < MSG_POOL_SIZE; i++)
    {
        if (msg_pool[i].used && msg_pool[i].receiver_pid == my_pid)
        {
            if (sender_pid)
                *sender_pid = msg_pool[i].sender_pid;
            if (type)
                *type = msg_pool[i].type;
            if (buf && len)
            {
                uint32_t copy_len = msg_pool[i].len < *len ? msg_pool[i].len : *len;
                memcpy(buf, msg_pool[i].data, copy_len);
                *len = copy_len;
            }
            msg_pool[i].used = false; // Slot freigeben
            return 0;
        }
    }
    return -1; // Keine Nachricht
}