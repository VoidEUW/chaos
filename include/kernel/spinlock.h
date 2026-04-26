// include/spinlock.h

typedef struct
{
    volatile int locked;
} spinlock_t;

void spinlock_acquire(spinlock_t *lock);
void spinlock_release(spinlock_t *lock);