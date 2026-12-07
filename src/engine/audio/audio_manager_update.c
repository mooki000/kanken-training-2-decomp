#include "game/task_runtime.h"

extern void func_001911f0(unsigned char mode, unsigned int param);

static void update_bgm(struct RuntimeBgmControl *bgm)
{
    if (bgm->bgm_id != -1 && bgm->bgm_handle->object == 0) {
        bgm->bgm_id = -1;
        if (bgm->bgm_flag_a != 0) {
            bgm->bgm_flag_a = 0;
            func_001911f0(0, 0);
            func_0010e670(&bgm->bgm_worker_a);
        }
        if (bgm->bgm_flag_b != 0) {
            bgm->bgm_flag_b = 0;
            func_001911f0(1, 0);
            func_0010e664(&bgm->bgm_worker_b);
        }
    }
}

static void update_slots(void)
{
    int i;
    struct RuntimeActiveSlot *slot;
    if (!bss_0029f540.active)
        return;
    slot = bss_0029f540.slots;
    for (i = 0; i < 16; ++i, ++slot) {
        if (slot->identifier != -1 && *slot->track == 0)
            slot->identifier = -1;
    }
}

static void update_channels(void)
{
    int i;
    struct RuntimePlaybackChannel *channel;
    if (!bss_0029f540.active)
        return;
    channel = bss_0029f540.channels;
    for (i = 0; i < 4; ++i, ++channel) {
        if (channel->resource != -1 && channel->handle->object == 0)
            channel->resource = -1;
    }
}

void func_00103424(void)
{
    if (!bss_0029f540.active)
        return;
    update_bgm(&bss_0029f540.bgm);
    update_slots();
    update_channels();
    func_0010e3a0(bss_0029f540.starter);
}
