#include "game/radar.h"
#include "game/screen.h"
#include "game/wave2_pure_c_decls.h"

extern struct RadarWidget *func_0015dedc(
    int a0, int a1,
    void (*cb1)(const struct RadarWidget *, int),
    void (*cb2)(const struct RadarWidget *, int),
    int a4, int a5,
    void (*cb3)(const struct RadarWidget *, int, int),
    int size);

static struct RadarChart *get_chart(const struct RadarWidget *widget, int index)
{
    return func_00167cec(widget, index);
}

static void set_chart_color(const struct RadarWidget *widget,
                            float r, float g, float b, float a)
{
    struct RadarChart *chart = get_chart(widget, 0);
    int i;
    if (chart != 0)
        chart->alpha.value = a;
    /* ORIGINAL BUG: a missing chart is nevertheless dereferenced by this loop. */
    for (i = 0; i < 16; ++i) {
        chart->colors[i].red = r;
        chart->colors[i].green = g;
        chart->colors[i].blue = b;
        chart->colors[i].alpha.word = chart->alpha.word;
    }
}

static void set_visible(struct DisplayObject *object, int active)
{
    switch (func_0017a9a0(object, 0)) {
    case 3:
        func_00195a08(object, 0, active);
        break;
    case 6:
        func_001826fc(object, active);
        break;
    case 5:
        func_0015e948(object, active);
        break;
    }
}

struct RadarWidget *func_001e5738(int count, float radius, float center_x,
                                  unsigned screen, int active,
                                  float center_y, float depth)
{
    struct RadarWidget *object =
        func_0015dedc(0, 0, func_001e5a20, func_001e59d4, 0, 0, func_00167918, 0x260);
    if (object != 0) {
        struct RadarChart *chart;
        int i;
        object->event.bound.base.position[0] = 0.0f;
        object->event.bound.base.position[1] = 0.0f;
        object->event.bound.base.position[2] = depth;
        /* [INFERENCE] Screen setter set_radar_display_screen may have been armlink-inlined
         * and removed; the historical helper identity is not established. */
        set_radar_display_screen(&object->event.bound, 0, screen);
        func_00181448(&object->event.bound);
        set_visible(&object->event.bound.base, active);

        set_chart_color(object, 0.0f, 0.0f, 0.0f, 0.6f);

        chart = get_chart(object, 0);
        if (chart != 0) {
            chart->flags = screen;
            chart->center_x = center_x;
            chart->center_y = center_y;
            chart->radius = radius;
            chart->count = count;
            chart->alpha.value = 1.0f;
            chart->scale.value = 1.0f;
            for (i = 0; i < 16; ++i)
                chart->values[i] = 1.0f;
        }
    }
    return object;
}
