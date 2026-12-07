#ifndef GAME_THREAD_START_H
#define GAME_THREAD_START_H

#include "game/runtime.h"
#include "game/result.h"

#ifdef __cplusplus
/* [INFERENCE] Inlined nn::os::Thread::Start<void *> front end shared by the
 * engine worker starters: it builds the void * parameter operations, starts
 * function on the caller-owned stack (no auto-allocated stack, core 0) and
 * treats a failed creation as fatal. */
inline void thread_start_or_fatal(struct WaitableHandle *thread,
    void (*function)(void *argument, void *context), void *parameter,
    void *stack_top, int priority)
{
    struct ThreadStartOps ops;
    ops.size = sizeof parameter;
    ops.copy = func_001107b4;
    ops.destroy = func_001107d0;
    ops.invoke = func_001107c4;
    Result result(func_0019dd50(thread, &ops, function, &parameter, stack_top, priority, 0, 0));
    switch (result.failed()) {
    case 0:
        break;
    default:
        func_0019dfbc(result.value);
        break;
    }
}

/* [INFERENCE] Stack-buffer overload of the same front end: the stack top is
 * derived from the caller's fixed-size stack array inside the inlined start. */
template <unsigned N>
inline void thread_start_or_fatal(struct WaitableHandle *thread,
    void (*function)(void *argument, void *context), void *parameter,
    unsigned char (&stack)[N], int priority)
{
    struct ThreadStartOps ops;
    ops.size = sizeof parameter;
    ops.copy = func_001107b4;
    ops.destroy = func_001107d0;
    ops.invoke = func_001107c4;
    Result result(func_0019dd50(thread, &ops, function, &parameter, stack + N, priority, 0, 0));
    switch (result.failed()) {
    case 0:
        break;
    default:
        func_0019dfbc(result.value);
        break;
    }
}
#endif

#endif
