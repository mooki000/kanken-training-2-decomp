#include "game/command_state.h"

/* [INFERENCE] The group builder at 0x00174cc8 copies these four trailing
 * fields together, separately from the three halfwords. The boundaries and
 * names of both inline helpers are inferred. Keeping this setter inside the
 * initializer also reproduces ARMCC's scheduling across the base constructor. */
static inline void set_position_and_option(W11PositionCommand &command,
                                          float x, float y, float z, unsigned option)
{
    command.position[0] = x;
    command.position[1] = y;
    command.position[2] = z;
    command.option = option;
}

static inline void initialize_command(W11PositionCommand &command,
                                      unsigned short resource, unsigned short kind,
                                      float x, float y, float z, unsigned option)
{
    command.resource = resource;
    command.kind = kind;
    command.flags = 0;
    set_position_and_option(command, x, y, z, option);
}

W11PositionCommand::W11PositionCommand(unsigned short resource_id, unsigned short command_kind,
                                       float x, float y, float z, unsigned command_option)
{
    initialize_command(*this, resource_id, command_kind, x, y, z, command_option);
}
