// kernel/ipc.c - Inter-process communication.

#include "../include/kernel/ipc.h"
#include "../include/kernel/process.h"
#include "../include/lib/string.h"

int ipc_send(uint32_t receiver_pid, uint32_t type, void *data, uint32_t len)
{
    for (int i = 0; i < MAX_PROCESSES; i++)
    {
        if (processes[i].pid == (int)receiver_pid)
        {
            if (processes[i].msg_queue->count >= IPC_QUEUE_SIZE)
                return -1; // Queue voll, Fehler zurückgeben
            processes[i].msg_queue->messages[processes[i].msg_queue->write] = (message_t){
                .sender_pid = processes[current_proc].pid,
                .receiver_pid = receiver_pid,
                .type = type,
                .len = len < 256 ? len : 256,
            };
            memcpy(processes[i].msg_queue->messages[processes[i].msg_queue->write].data, data, len < 256 ? len : 256);
            processes[i].msg_queue->write = (processes[i].msg_queue->write + 1) % IPC_QUEUE_SIZE;
            if (processes[i].msg_queue->count < IPC_QUEUE_SIZE)
                processes[i].msg_queue->count++;
            return 0; // Erfolg
        }
    }
    return -1; // Fehler
}

int ipc_receive(uint32_t *sender_pid, uint32_t *type, void *buffer, uint32_t *len)
{
    process_t *proc = &processes[current_proc];
    if (proc->msg_queue->count == 0)
        return -1; // Keine Nachrichten, Fehler zurückgeben
    message_t *msg = &proc->msg_queue->messages[proc->msg_queue->read];
    if (sender_pid) *sender_pid = msg->sender_pid;
    if (type) *type = msg->type;
    if (buffer && len)
    {
        uint32_t copy_len = msg->len < *len ? msg->len : *len;
        memcpy(buffer, msg->data, copy_len);
        *len = copy_len;
    }
    proc->msg_queue->read = (proc->msg_queue->read + 1) % IPC_QUEUE_SIZE;
    proc->msg_queue->count--;
    return 0; // Erfolg
}