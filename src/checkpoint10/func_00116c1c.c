#include "game/radar.h"
#include "game/shader.h"

extern const unsigned short data_0021c744[6];
extern const float data_0021c750[4];

void func_00116c1c(struct RendererState *state)
{
    func_0018da44(2, state->buffers);
    func_00193d64(0x8893, state->buffers[0]);
    func_0018d8e4(0x8893, sizeof(data_0021c744), data_0021c744, 0x88e4);
    func_00193d64(0x8893, 0);
    func_00193d64(0x8892, state->buffers[1]);
    func_0018d8e4(0x8892, sizeof(data_0021c750), data_0021c750, 0x88e4);
    func_00193d64(0x8892, 0);
}
