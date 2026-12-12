#include "game/object_manager.h"

/* The outer ServiceWorker.service receives a void pointer. The inner
 * SoundFrameUserCallback takes an uptr (unsigned int on this target). */
struct ManagerCallbackBinding {
    void (*callback)(unsigned int context);
    unsigned int context;
};

/* [INFERENCE] The source-level binding accessor is reconstructed from the
 * shared callback/context fields; its historical identity is not recovered. */
static struct ManagerCallbackBinding get_binding(const struct ObjectManager *owner)
{
    struct ManagerCallbackBinding binding;
    binding.context = owner->callback_context;
    binding.callback = owner->callback;
    return binding;
}
void func_00149474(void *manager)
{
    const struct ObjectManager *owner = manager;
    if (get_binding(owner).callback) {
        struct ManagerCallbackBinding binding = get_binding(owner);
        binding.callback(binding.context);
    }
}
