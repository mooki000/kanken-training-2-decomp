#include "game/sound_base_state.h"

void func_001d57e4(struct VoiceState001d57e4 *self)
{
    func_0016a068(&self->base);
    self->flag5d = 0;
    self->value60 = 1.0f;
    self->flag5e = 0x40;
    self->field64 = 0;
    self->field68 = 0;
    self->field6c = -1;
    self->value88 = 1.0f;
    self->flag91 = 0x40;
    self->flag92 = 0;
    self->flag94 = 0;
    __schedule_barrier();
    self->flag95 = 0;
    self->flag93 = 0x7f;
    func_0017e818(&self->timing);
    self->flag5c = 0;
    self->field9c = 0;
    self->flag5f = -1;
    self->flaga0 = 0;
    self->flaga2 = 0;
    self->flaga3 = 0;
    self->flaga1 = 1;
}
