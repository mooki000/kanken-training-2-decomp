#include "game/resource_runtime.h"
#include "game/scene_animation.h"
#include "game/startup.h"

struct FrameAdvance {
    float count;
    float speed;
    float step;
};

extern void func_00145998(struct ResourceEvent *object, int index);

static void advance_fixed_track(struct DisplayBinding *track, float length)
{
    track->flags &= ~0x10u;
    if (track->flags & 1) {
        float prev = track->value;
        struct FrameAdvance advance;
        float frame;

        advance.speed = track->speed;
        advance.step = advance.speed * bss_00495b30.nominalFrames;
        advance.count = (float)data_0023fdc8.current;
        frame = prev + advance.count * advance.step;
        if (frame < 0.0f) {
            frame += length;
            track->flags |= 0x10;
        } else if (!(frame < length)) {
            frame -= length;
            track->flags |= 0x10;
        }

        switch (track->mode) {
        case 1:
            if (advance.speed < 0.0f) {
                if (frame < track->duration)
                    frame = track->duration;
            } else if (advance.speed > 0.0f) {
                if (frame > track->duration)
                    frame = track->duration;
            }
            break;
        case 2:
            if (track->flags & 0x10)
                frame = prev;
            break;
        }
        track->value = frame;
    }
}

void func_00141ab0(void)
{
    struct ResourceEvent *object = data_00242238.events;
    int i;

    if (!object)
        return;

    i = 0;
    if (data_00242238.count > 0) {
        do {
            if (object->bound.active) {
                switch (object->bound.base.types[0]) {
                case 1:
                    {
                        struct ResourceEvent *obj = object;
                        int track_index = 0;
                        /* ORIGINAL BUG: obj->bound.bindings[0] is dereferenced without a null check. */
                        struct DisplayBinding *track = obj->bound.bindings[track_index];

                        if ((track->flags & 1) && track->action.callback)
                            track->action.callback(obj, track_index);
                    }
                    break;
                case 2:
                case 6:
                    /* ORIGINAL BUG: object->bound.bindings[0] is dereferenced without a null check. */
                    advance_fixed_track(object->bound.bindings[0], 60.0f);
                    break;
                case 3:
                    func_00135908(object, 0);
                    break;
                case 4:
                    func_00145998(object, 0);
                    break;
                default:
                    break;
                }
            }
            ++object;
        } while (++i < data_00242238.count);
    }
}
