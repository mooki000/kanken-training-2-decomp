#include "game/window_configuration.h"

namespace S2073fc {

WindowMotion::WindowMotion(int mode, float mode_offset, int screen, float screen_offset,
                           int first, float first_offset, int second, float second_offset,
                           int third, float third_offset)
{
    this->mode = mode;
    this->screen = screen;
    this->related[0] = first;
    this->related[1] = second;
    this->related[2] = third;
    this->offsets[0] = mode_offset;
    this->offsets[1] = screen_offset;
    this->offsets[2] = first_offset;
    this->offsets[3] = second_offset;
    this->offsets[4] = third_offset;
}

}
