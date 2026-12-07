#include "game/screen.h"
#include "game/input_device.h"

void func_0015e830(DisplayPaneLink *alignment, unsigned value)
{
    alignment->pane->SetTextPositionV(value);
    alignment->pane->SetBasePositionV(value);
}
