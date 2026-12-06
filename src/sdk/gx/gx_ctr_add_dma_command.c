#include "game/graphics_state.h"

void func_001375bc(const void *source, void *destination, unsigned size,
                   unsigned flags, int validate_source)
{
    struct GraphicsTransferCommand command;
    if (validate_source != 0) {
        if ((unsigned)source < 0x1f000000u || (unsigned)source >= 0x1f600000u)
            return;
    }
    {
        const struct GraphicsTransferCommand * const *initial = &data_00243784.command;
        command = **initial;
    }
    command.header.opcode = 0;
    command.header.channel = data_00243784.channel;
    command.parameters[0] = (unsigned)destination;
    command.parameters[1] = (unsigned)source;
    command.parameters[2] = size;
    *(unsigned *)&command.final = flags;
    func_00182bb0(&func_001861c4()->commands, &command);
}
