#include "game/functions.h"
#include "game/service_runtime.h"
#include "game/object_manager.h"
#include "game/static_objects.h"

extern "C" struct StreamMutex bss_0049eeb8;

static void register_static_object(void *object, void (*image_base)(void),
                                   ObjectDestructor destroy)
{
    /* [INFERENCE] Registration identity at rewritten calls. */
    func_00164ebc(object, destroy, image_base);
}

static StreamMutex *initialize_mutex(StreamMutex *mutex)
{
    mutex->critical.state = 0;
    func_00195ec4(mutex);
    return mutex;
}

extern "C" void func_001f57d4(void)
{
    StreamMutex *mutex = initialize_mutex(&bss_0049eeb8);
    register_static_object(mutex, func_00100000, func_001c519c);
}
