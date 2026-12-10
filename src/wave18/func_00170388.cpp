#include "game/input.h"

PointerState::PointerState()
{
    active = false;
    released = false;
    position.x = 0.0f;
    position.y = 0.0f;
    previous_active = false;
    previous_released = false;
    previous_position.x = 0.0f;
    previous_position.y = 0.0f;
    tracking = false;
    start_position.x = 0.0f;
    start_position.y = 0.0f;
}
