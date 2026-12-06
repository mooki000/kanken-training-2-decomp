#include "game/transition.h"
struct ExamScene *set_completion(struct ExamScene *state, int completion)
{
    state->base.index = completion;
    return state;
}
