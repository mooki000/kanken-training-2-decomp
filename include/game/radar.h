#ifndef GAME_RADAR_H
#define GAME_RADAR_H

#include "game/screen.h" 

union RadarFloatWord {
    float value;
    int word;
};

struct RadarColor {
    float red;
    float green;
    float blue;
    union RadarFloatWord alpha;
};

struct RadarChart {
    unsigned buffers[2];
    unsigned flags;
    float center_x;
    float center_y;
    float radius;
    int count;
    union RadarFloatWord alpha;
    union RadarFloatWord scale;
    float values[16];
    unsigned char reserved64[8];
    float coordinates[48];
    struct RadarColor colors[17];
#ifndef __cplusplus
    unsigned short indices[];
#endif
};

/* [INFERENCE] Type-4 custom-draw ResourceEvent whose bindings[index]->payload.chart
 * holds a RadarChart; embedding ResourceEvent allows cast-free pool/display calls. */
struct RadarWidget {
    struct ResourceEvent event;
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct RadarChart *func_00167cec(const struct RadarWidget *widget, int index);
extern void func_00167918(const struct RadarWidget *widget, int index, int draw);
extern void func_001705a8(const struct RadarWidget *widget, float red, float green,
                          float blue, float alpha);
extern void func_0018da44(int count, unsigned *handles);
extern void func_00193d64(unsigned target, unsigned handle);
extern void func_0018d8e4(unsigned target, unsigned size, const void *source, unsigned usage);
extern void func_001e5a20(const struct RadarWidget *widget, int index);
extern void func_001e59d4(const struct RadarWidget *widget, int index);
extern struct RadarWidget *func_001e5738(int count, float radius, float center_x,
                                         unsigned screen, int active,
                                         float center_y, float depth);
#ifdef __cplusplus
}
#endif

#endif
