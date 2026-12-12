#include "game/radar.h"

/* [INFERENCE] Custom-draw setup. The two intermediate callback slots are
 * null at the sole direct call; their precise prototypes are not established. */
extern struct RadarWidget *func_0015dedc(struct RadarWidget *widget, int index,
    void (*init)(const struct RadarWidget *, int),
    void (*release)(const struct RadarWidget *, int),
    void (*callback1)(const struct RadarWidget *, int),
    void (*callback2)(const struct RadarWidget *, int),
    void (*render)(const struct RadarWidget *, int, int), unsigned size);

/* Retain the inlined getter: direct calls change ARMCC's register allocation
 * in the vertex color loop even though the two lookups are the same. */
static struct RadarChart *get_chart(const struct RadarWidget *widget, int index)
{
    return func_00167cec(widget, index);
}

/* [INFERENCE] Inlined counterpart of func_001705a8 for a non-null widget.
 * ORIGINAL BUG: only the alpha write checks chart. The loop assumes a
 * valid chart, as does the buffer initializer func_001e5a20. */
static void set_chart_color(const struct RadarWidget *widget, float red, float green,
                            float blue, float alpha)
{
    struct RadarChart *chart = get_chart(widget, 0);
    int i;
    if (chart)
        chart->alpha.value = alpha;
    for (i = 0; i < 16; ++i) {
        chart->colors[i].red = red;
        chart->colors[i].green = green;
        chart->colors[i].blue = blue;
        /* As in func_001705a8, copy the complete alpha object. Its active
         * member stays value; scalar float assignment changes the transfer. */
        chart->colors[i].alpha = chart->alpha;
    }
}

/* [INFERENCE] Inlined visibility dispatch on the first binding. */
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
    struct RadarWidget *widget =
        func_0015dedc(0, 0, func_001e5a20, func_001e59d4, 0, 0, func_00167918, 0x260);
    if (widget) {
        struct RadarChart *chart;
        int i;
        widget->event.bound.base.position[0] = 0.0f;
        widget->event.bound.base.position[1] = 0.0f;
        widget->event.bound.base.position[2] = depth;
        /* [INFERENCE] The removed setter takes slot zero, not the enqueue. */
        bound_display_set_screen(&widget->event.bound, 0, screen);
        func_00181448(&widget->event.bound);
        set_visible(&widget->event.bound.base, active);
        set_chart_color(widget, 0.0f, 0.0f, 0.0f, 0.6f);

        chart = get_chart(widget, 0);
        if (chart) {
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
    return widget;
}
