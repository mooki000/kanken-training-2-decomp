/* [INFERENCE] Inserts a ServiceCallbackNode into data_00242a6c's priority-ordered
 * doubly linked notification list while holding bss_0049eeac. */
#include "game/service_callbacks.h"
#include "game/synchronization.h"
#include "game/stream_manager.h"

extern "C" void func_00146590(struct ServiceCallbackNode *node)
{
    StreamLockGuard guard(&bss_0049eeac);
    /* ORIGINAL BUG: node is not checked for null before dereferencing
     * node->previous/next/priority. */
    if (node->previous != 0 || node->next != 0 || data_00242a6c.notifications == node)
        return;
    struct ServiceCallbackNode *cur = data_00242a6c.notifications;
    if (cur == 0) {
        data_00242a6c.notifications = node;
        data_00242a6c.notifications_tail = node;
        node->previous = 0;
        return;
    }
    while (cur != 0) {
        if (cur->priority > node->priority) {
            node->previous = cur->previous;
            node->next = cur;
            if (cur->previous == 0)
                data_00242a6c.notifications = node;
            else
                cur->previous->next = node;
            cur->previous = node;
            return;
        }
        cur = cur->next;
    }
    data_00242a6c.notifications_tail->next = node;
    node->previous = data_00242a6c.notifications_tail;
    node->next = 0;
    data_00242a6c.notifications_tail = node;
}
