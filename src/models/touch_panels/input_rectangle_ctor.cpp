#include "game/input.h"

/* [INFERENCE] The retained four-component setter has the same store as this
 * constructor. The caller also consumes the constructor's returned this. */
InputRectangle::InputRectangle(float left, float top, float w, float h)
    : x(left), y(top), width(w), height(h)
{
}
