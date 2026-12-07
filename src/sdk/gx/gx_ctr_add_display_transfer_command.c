#include "game/graphics_state.h"
#include "game/wave2_pure_c_decls.h"

void func_00137adc(const void *input, unsigned input_width,
                   unsigned input_height, void *output,
                   unsigned output_width, unsigned output_height,
                   unsigned flags)
{
    struct GraphicsTransferCommand command;
    {
        const struct GraphicsTransferCommand * const *initial = &data_00243784.command;
        command = **initial;
    }
    command.header.opcode = 3;
    command.header.channel = data_00243784.channel;
    command.parameters[0] = (unsigned)input;
    command.parameters[1] = (unsigned)output;
    command.parameters[2] = input_width | (input_height << 16);
    command.parameters[3] = output_width | (output_height << 16);
    command.parameters[4] = flags;
    func_00182bb0(&func_001861c4()->commands, &command);
}
