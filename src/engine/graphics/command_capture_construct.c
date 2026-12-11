#include "game/command_capture.h"

/* Clears one capture record. Written for this project. The record's two
 * 8-byte members are 64-bit integers (game/command_capture.h). */
struct CommandCapture *func_001c218c(struct CommandCapture *capture)
{
    capture->reserved00 = 0;
    capture->count = 0;
    capture->first_tick = 0;
    capture->second_tick = 0;
    capture->reserved18 = 0.0f;
    capture->reserved1c = 0;
    return capture;
}
