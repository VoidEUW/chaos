// kernel/spinlock.c 

#include "../include/kernel/spinlock.h"

void spinlock_acquire(spinlock_t* lock) {
    __asm__ volatile (
        "1:\n"
        "lock xchgl %0, %1\n"  // atomic: tausche lock.locked mit 1
        "test %0, %0\n"         // war es schon 1?
        "jnz 1b\n"              // ja → nochmal versuchen (spin)
        : "=r"((int){1}), "+m"(lock->locked)
        : : "memory"
    );
}

void spinlock_release(spinlock_t* lock) {
    lock->locked = 0;
}