/* SPDX-License-Identifier: GPL-3.0-only
 * Adapted from NintendoWare4Ctr (commit 15ddb5632db5a6f0d2f46e3827fc78df468684bd).
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * GNU GPL version 3; see src/nw4c/LICENSE.txt and THIRD_PARTY.md.
 */
#include "game/runtime.h"
#include "game/sound_runtime.h"
#include "game/stream_manager.h"

struct SequenceStartPayload {
    unsigned short words[4];
    unsigned short mask;
    unsigned char rest[0x50 - 10];
};

struct SequenceStartCmdEvent : StreamEvent {
    SequenceStartPayload info;
};

/* [INFERENCE] Partial extension view over SequenceSound matching the
 * existing SequenceCommandSound pattern in include/game/sound_runtime.h. */
struct SequenceStartSound : SequenceSound {
    unsigned char reserved230[0x328c - 0x230];
    unsigned short mask;
};

static SequenceStartCmdEvent *alloc_cmd27(StreamManager *mgr)
{
    SequenceStartCmdEvent *ev = static_cast<SequenceStartCmdEvent *>(
        func_0019147c(mgr, sizeof(SequenceStartCmdEvent) / 4));
    ev->start = mgr->write_index;
    return ev;
}

extern "C" void func_001d3164(SequenceStartSound *self, const SequenceStartPayload *info)
{
    self->mask = info->mask;
    StreamManager *mgr = func_001916e8();
    SequenceStartCmdEvent *ev = alloc_cmd27(mgr);
    ev->opcode = 0x27;
    ev->object = &self->playback;
    func_00192720(&ev->info, info, sizeof(SequenceStartPayload));
    func_00191458(mgr, ev);
}
