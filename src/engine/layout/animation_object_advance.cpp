#include "game/scene_animation.h"
#include "game/startup.h"
#include <nw/lyt/lyt_Animation.h>

struct FrameAdvance { float count; float speed; float step; };

void func_00135908(struct ResourceEvent *object, int index)
{
    struct DisplayBinding *track = object->bound.bindings[index];
    float frame;
    float length;
    struct FrameAdvance advance;

    /* ORIGINAL BUG: object->bound.bindings[index] is dereferenced without a null check. */
    if (!track->target)
        return;
    track->flags &= ~0x10u;
    if (!(track->flags & 1))
        return;

    frame = track->target->GetFrame();
    /* Use the frame count directly: the equivalent GetFrameMax wrapper
     * changes the scheduling of this conversion and the frame advance. */
    length = (float)track->target->GetFrameSize();
    advance.count = (float)data_0023fdc8.current;
    advance.speed = track->speed;
    advance.step = advance.speed * bss_00495b30.nominalFrames;
    frame += advance.count * advance.step;
    if (frame < 0.0f) {
        frame += length;
        track->flags |= 0x10;
    } else if (frame >= length) {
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
            frame = track->value;
        break;
    }
    track->value = frame;
    track->target->SetFrame(frame);
}
