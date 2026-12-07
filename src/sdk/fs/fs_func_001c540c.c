#include "game/command_group.h"
#include "game/path_iterator.h"

/* Clears the path iterator that func_001c52e8 and func_001c5354 advance (func_002171f4). */
void func_001c540c(struct PathIterator *iterator)
{
    iterator->begin = 0;
    iterator->end = 0;
    iterator->next = 0;
    iterator->finished = 0;
}
