#include "game/stream_manager.h"

struct AudioStreamCallbackOwner {
    unsigned char reserved00[0x1b8];
    void *callback;
    void *context;
    unsigned int field1c0;
    struct StreamMutex mutex;
    unsigned char reserved1d0[0x26];
    unsigned char enabled;
};

static __forceinline void acquire_guard(struct StreamLockGuard *guard,
                                       struct StreamMutex *mutex)
{
    guard->mutex = mutex;
    func_00192bd8(guard->mutex);
}

static __forceinline void release_guard(struct StreamLockGuard *guard)
{
    func_00195d74(guard->mutex);
}

static void set_callback_locked(struct AudioStreamCallbackOwner *owner,
                                void *callback, void *context)
{
    struct StreamLockGuard guard;
    acquire_guard(&guard, &owner->mutex);
    if (owner->enabled != 0 && callback != 0) {
        owner->field1c0 = 0;
        owner->callback = callback;
        owner->context = context;
        release_guard(&guard);
        return;
    }
    release_guard(&guard);
}

void func_001470d0(struct AudioStreamCallbackOwner *owner, void *callback, void *context)
{
    set_callback_locked(owner, callback, context);
}
