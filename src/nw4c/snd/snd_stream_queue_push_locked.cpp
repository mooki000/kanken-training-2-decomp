#include "game/audio_tasks.h"
#include "game/stream_manager.h"

extern "C" int func_0014a7e0(struct StreamQueue *queue, void *value)
{
    StreamLockGuard lock(&queue->mutex);
    int count = queue->count;
    if (queue->capacity > (unsigned int)count) {
        queue->slots[((unsigned int)count + queue->read_index) % queue->capacity] =
            static_cast<struct StreamEvent *>(value);
        (*(volatile int *)&queue->count)++;
        if ((int)(*(const volatile unsigned int *)&queue->field2c) > 0) {
            func_00181280(&queue->readable, 1);
        }
        return 1;
    }
    return 0;
}
