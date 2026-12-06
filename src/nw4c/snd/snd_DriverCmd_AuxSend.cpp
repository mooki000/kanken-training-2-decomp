/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr (commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/sound_runtime.h"
#include "game/stream_manager.h"

struct MoveFloat {
    float origin;
    float target;
    int frame;
    int counter;

    float GetValue() const {
        if (counter >= frame) return target;
        return origin + (target - origin) * counter / frame;
    }
};

struct AuxSendEvent : StreamEvent {
    unsigned mask;
    float value;
};

/* [INFERENCE] Partial extension view over SequenceSound matching the
 * existing SequenceCommandSound pattern in include/game/sound_runtime.h. */
struct SequenceAuxSendSound : SequenceSound {
    unsigned char reserved230[0x3048 - 0x230];
    MoveFloat sends[4];
    unsigned char reserved3088[0x328c - 0x3088];
    unsigned short dirty_mask;
};

extern "C" void func_001d29c8(SequenceAuxSendSound *sound);

static AuxSendEvent *allocate_cmd(StreamManager *mgr) {
    AuxSendEvent *ev = static_cast<AuxSendEvent *>(func_0019147c(mgr, sizeof(AuxSendEvent) / 4));
    ev->start = mgr->write_index;
    return ev;
}

extern "C" void func_001d2ec8(SequenceAuxSendSound *sound)
{
    func_001d29c8(sound);
    StreamManager *mgr = func_001916e8();
    unsigned short mask = sound->dirty_mask;
    for (unsigned i = 0; i < 4; ++i) {
        if ((mask & 1) != 0) {
            AuxSendEvent *ev = allocate_cmd(mgr);
            ev->opcode = 0x2d;
            ev->object = &sound->playback;
            ev->mask = 1u << i;
            ev->value = sound->sends[i].GetValue();
            func_00191458(mgr, ev);
        }
        mask >>= 1;
    }
}
