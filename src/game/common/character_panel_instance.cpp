#include "game/character_panel.h"
#include "game/resource_runtime.h"

/* [INFERENCE] CharacterPanel destructor: releases the panel through its
 * teardown routine. Registered for the function-local static below. */
CharacterPanel::~CharacterPanel()
{
    func_001b5114(this);
}

/* [INFERENCE] Guard release and static-destructor registration were erased by
 * armlink; the native local static keeps the C++ lifetime semantics (same
 * shape as the accepted func_001b6400 and func_001b44fc). */
extern "C" CharacterPanel *func_001b50bc()
{
    static CharacterPanel bss_00246eb0;
    return &bss_00246eb0;
}
