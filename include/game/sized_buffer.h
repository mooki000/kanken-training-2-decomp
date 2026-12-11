#ifndef GAME_SIZED_BUFFER_H
#define GAME_SIZED_BUFFER_H

struct ResetStateData;

#include "game/runtime.h"

/* [INFERENCE] Descriptive names; widths and offsets follow matching clients.
 * Both functions take the text display buffer whose header is ResetStateData
 * (game/input_device.h) and a glyph count; the previous SizedBuffer spelling
 * named an unrelated 12-byte object of game/object_pool.h. */
#ifdef __cplusplus
extern "C" {
#endif
struct ResetStateData *func_0011481c(struct ResetStateData *buffer, unsigned count);
extern struct ResetStateData *func_0010c4f4(struct ResetStateData *buffer, unsigned count);
#ifdef __cplusplus
}
#endif

#endif
