#include "game/object_manager.h"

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

static void set_frame_samples_locked(struct ObjectManager *manager,
                                     struct FrameTime *samples, int capacity)
{
    struct StreamLockGuard guard;
    acquire_guard(&guard, &manager->lock);
    if (manager->frame_sampling_enabled != 0 && samples != 0) {
        manager->count = 0;
        manager->samples = samples;
        manager->capacity = capacity;
        release_guard(&guard);
        return;
    }
    release_guard(&guard);
}

void func_001470d0(struct ObjectManager *manager, struct FrameTime *samples, int capacity)
{
    set_frame_samples_locked(manager, samples, capacity);
}
