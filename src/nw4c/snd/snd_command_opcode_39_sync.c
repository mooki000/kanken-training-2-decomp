#include "game/stream_manager.h"

struct SoundCommand39 {
    struct StreamEvent *next;
    unsigned char opcode;
    unsigned char reserved05[3];
    unsigned int serial;
    unsigned int start;
    unsigned char mode;
    unsigned char reserved11[7];
    unsigned int param;
};

union SoundCommand39Packet {
    struct StreamEvent base;
    struct SoundCommand39 cmd;
};

static union SoundCommand39Packet *allocate_command(struct StreamManager *manager, unsigned words)
{
    union SoundCommand39Packet *packet = func_0019147c(manager, words);
    packet->cmd.start = manager->write_index;
    return packet;
}

void func_001911f0(unsigned char mode, unsigned int param)
{
    struct StreamManager *manager = func_001916e8();
    union SoundCommand39Packet *packet = allocate_command(manager, 7);
    unsigned serial;
    packet->cmd.opcode = 0x39;
    packet->cmd.mode = mode;
    packet->cmd.param = param;
    func_00191458(manager, &packet->base);
    serial = func_001912b0(manager, 1);
    func_0019124c(manager, serial);
}
