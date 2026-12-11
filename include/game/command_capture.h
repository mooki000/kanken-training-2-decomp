#ifndef GAME_COMMAND_CAPTURE_H
#define GAME_COMMAND_CAPTURE_H

/* [INFERENCE] One 32-byte graphics command capture record. count is written by
 * func_00107358. The two 8-byte members are 64-bit integers: the constructor
 * func_001c218c clears each as a two-word value. [INFERENCE] They are named
 * ticks because the uncredited func_0010ace8 stores svcGetSystemTick results
 * at +8 and +0x10; the roles of +0, +0x18 and +0x1c are unknown. */
struct CommandCapture {
    unsigned reserved00;
    unsigned count;
    long long first_tick;
    long long second_tick;
    float reserved18;
    unsigned char reserved1c;
    unsigned char reserved1d[3];
};

#ifdef __cplusplus
extern "C" {
#endif
/* Element constructor of the capture arrays; returns its argument. */
extern struct CommandCapture *func_001c218c(struct CommandCapture *capture);
#ifdef __cplusplus
}
#endif

#endif
