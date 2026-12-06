#include "game/stream_manager.h"

/* [INFERENCE] Callback owner holding result word at +0x180 and StreamMutex at +0x184. */
struct ResultCallbackOwner {
    unsigned char reserved00[0x180];
    unsigned result;
    struct StreamMutex mutex;
};

void func_001d4078(unsigned result, struct ResultCallbackOwner *owner)
{
    if (owner) {
        struct StreamMutex *mutex = &owner->mutex;
        func_00192bd8(mutex);
        owner->result = result;
        func_00195d74(mutex);
    }
}
