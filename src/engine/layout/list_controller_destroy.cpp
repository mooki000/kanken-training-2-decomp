#include <stddef.h>
#include "game/list_controller.h"
#include "game/runtime.h"

/* [INFERENCE] Tears down one list group in reverse member order. The group's
 * vector, rectangle and pointer members have empty out-of-line destructors
 * that return their object; each call below is bound to func_001ef884 and
 * rewritten by armlink (inline_nop), and the next member is addressed from
 * the returned pointer as compiler-generated member destruction does. The
 * historical destructor identities are not recoverable from the erased calls. */
static inline void destroy_group(W6ListGroup *group)
{
    char *p = static_cast<char *>(func_001ef884(group->velocity));
    p = static_cast<char *>(func_001ef884(p - (offsetof(W6ListGroup, velocity) - offsetof(W6ListGroup, base))));
    p = static_cast<char *>(func_001ef884(p - (offsetof(W6ListGroup, base) - offsetof(W6ListGroup, effective))));
    p = static_cast<char *>(func_001ef884(p - (offsetof(W6ListGroup, effective) - offsetof(W6ListGroup, displacement))));
    p = static_cast<char *>(func_001ef884(p - (offsetof(W6ListGroup, displacement) - offsetof(W6ListGroup, position))));
    p = static_cast<char *>(func_001ef884(p - (offsetof(W6ListGroup, position) - offsetof(W6ListGroup, bounds))));
    p = static_cast<char *>(func_001ef884(p - (offsetof(W6ListGroup, bounds) - offsetof(W6ListGroup, clip_rect))));
    p = static_cast<char *>(func_001ef884(p - (offsetof(W6ListGroup, clip_rect) - offsetof(W6ListGroup, pointer))));
    func_001852f4(p - offsetof(W6ListGroup, pointer));
}

static inline void clear_slot(W6ListController *screen, int index)
{
    if (screen->lists[index] != 0) {
        W6ListGroup *group = screen->lists[index];
        func_001e8810(screen, index);
        destroy_group(group);
        screen->lists[index] = 0;
    }
}

/* [INFERENCE] List-controller teardown: releases every group's items through
 * func_001e8810, destroys and frees the group, and returns the controller. */
static inline void clear_all(W6ListController *screen)
{
    for (int i = 0; i < 20; ++i)
        clear_slot(screen, i);
}

extern "C" W6ListController *func_001e9f70(W6ListController *screen)
{
    clear_all(screen);
    return screen;
}
