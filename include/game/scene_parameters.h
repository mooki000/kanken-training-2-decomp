#ifndef GAME_SCENE_PARAMETERS_H
#define GAME_SCENE_PARAMETERS_H

#include "game/command_state.h"
#include "game/playback_screen.h"
#include "game/controller_transitions.h"
#include "game/messages.h"

#ifdef __cplusplus
/* [INFERENCE] Value-construction subclasses adding zero storage to ParameterValue. */
struct ParameterSelection : ParameterValue {
    explicit ParameterSelection(int initial) { value = initial; }
    ParameterSelection();
};
struct ParameterSequence : ParameterValue {
    explicit ParameterSequence(int initial) { value = initial; }
    ParameterSequence();
};

#endif

#endif
