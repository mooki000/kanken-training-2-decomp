#ifndef GAME_INPUT_H
#define GAME_INPUT_H

#include <stdbool.h>
#include "ctr/svc.h"
#include "game/memory_arena.h"
#include "game/input_memory.h"

struct InputController;
struct W6ListItem;
struct W6ListController;

struct InputCalibration {
    short minimum[3], maximum[3];
    unsigned char mode, reserved0d;
    short threshold;
    float scale, limit, offset[3];
};

struct MotionInputVTable;
struct TouchInputService {
    CtrHandle handle;
    const volatile struct TouchRing *ring;
};
struct SensorInputService {
    CtrHandle handle;
    const volatile struct SensorRing *ring;
};
struct MotionInputService {
    const struct MotionInputVTable *vtable;
    CtrHandle handle;
    const volatile struct MotionRing *ring;
};
struct AuxiliaryInputService {
    CtrHandle handle;
    const volatile struct AuxiliaryInputRing *ring;
};
/* Initializer001f58d4 and cleanup001c5690 establish this complete aggregate;
 * getter0010c12c returns its actual touch subobject at +8. */
struct InputService {
    CtrHandle handle;
    const volatile struct ButtonRing *ring;
    struct TouchInputService touch;
    struct SensorInputService sensor;
    struct MotionInputService motion;
    struct AuxiliaryInputService auxiliary;
    struct MappedMemoryBlock mapping;
};

struct InputReader {
    struct InputService *service;
    int index;
    unsigned previous_held;
    struct InputCalibration calibration;
    unsigned char first_sample;
    unsigned char reserved31[7];
    long long previous_time;
};

struct ButtonSample {
    unsigned held;
    unsigned pressed;
    unsigned released;
    short x, y;
};

struct InputServiceConfiguration {
    const void *reserved00[2];
    const char *service_name;
};

struct InputRectangle {
    float x, y, width, height;
#ifdef __cplusplus
    InputRectangle() {}
    InputRectangle(float x, float y, float width, float height);
    /* [INFERENCE] callee identity: inlined by armlink; bound to 0x0018f7f0
     * (empty BX LR) in config/names.json to model the erased destructor NOP at
     * func_001e8810+0x74. Historical destructor identity and call provenance
     * are not independently recoverable from the erased NOP bytes. */
    ~InputRectangle();
    static void operator delete(void *allocation);
#endif
};

struct InputPoint {
    float x, y;
};

struct PointerState {
    bool active, released;
    unsigned char reserved02[2];
    struct InputPoint position;
    bool previous_active, previous_released;
    unsigned char reserved0e[2];
    struct InputPoint previous_position;
    bool tracking;
    unsigned char reserved19[3];
    struct InputPoint start_position;
#ifdef __cplusplus
    PointerState();
    void clear();
#endif
};
#ifdef __cplusplus
extern "C" {
#endif
/* Moved from game/animation.h (which includes this header) so the InputSnapshot
 * constructor below can call it. */
void func_001670e4(struct InputRectangle *destination, float x, float y, float z, float w);
#ifdef __cplusplus
}
#endif

struct InputSnapshot {
    struct PointerState pointer;
    struct InputRectangle rectangle;
    unsigned int state;
#ifdef __cplusplus
    /* [INFERENCE] Qualification: the retail constructor stores the rectangle twice.
     * The first store is a four-float InputRectangle constructor whose returned
     * this the caller consumes; armlink removed that 8-byte helper (R1; its
     * definition is src/models/touch_panels/input_rectangle_ctor.cpp). The second
     * is the retained setter func_001670e4. Both callee identities are inferred
     * from the VFP inputs, the subobject offset and the store pattern. */
    InputSnapshot() : rectangle(0, 0, 0, 0), state(0)
    {
        func_001670e4(&rectangle, 0, 0, 0, 0);
    }
#endif
};

struct InputMode {
    unsigned int value;
};

struct TouchDeviceState {
    unsigned char reserved00[4];
    unsigned direction;
    unsigned char reserved08[4];
    unsigned int active;
    unsigned buttons;
    unsigned reserved14;
    unsigned flags;
    unsigned char reserved1c[8];
    unsigned int released;
    unsigned char reserved28[0x10];
    struct InputPoint position;
};

/* [INFERENCE] Pointer, hit rectangle and state word of a drag tracker. The
 * layout is InputSnapshot's, but the scroll component's constructor
 * (0x001b43bc) builds it with the four-float rectangle constructor only: it
 * neither clears the state word nor calls the retained rectangle setter, so
 * the tracker does not use InputSnapshot's constructor. */
struct TouchSample {
    struct PointerState pointer;
    struct InputRectangle rectangle;
    unsigned int state;
#ifdef __cplusplus
    TouchSample() : rectangle(0, 0, 0, 0) {}
#endif
};

/* [INFERENCE] Tracking extends the coordinate/state sample.
 * Only the held/reference/history tail is newly witnessed here. */
struct TouchMotion {
    struct TouchSample sample;
    int held;
    float reference;
    float previous;
};


#ifdef __cplusplus
extern "C" {
#endif
extern struct TouchDeviceState bss_004972d8;
extern struct InputService bss_004b1fb0;
extern const struct InputServiceConfiguration data_0021b0ec;
extern unsigned char data_00242c50[];
extern struct InputController *func_00185044(void);
extern void func_00137128(struct InputController *controller);
extern int func_001137c4(struct InputService *service, const char *service_name);
extern unsigned func_00121d28(unsigned *memory, unsigned *buttons, unsigned *touch,
                             unsigned *sensor, unsigned *motion, unsigned *auxiliary);
extern unsigned char data_00242c38;
extern CtrResult func_0013672c(struct MappedMemoryBlock *block, CtrHandle handle,
                              unsigned size, unsigned char read_only);
extern struct InputCalibration *func_00113b90(struct InputCalibration *calibration);
extern void func_001139e4(struct InputCalibration *calibration, int minimum, int maximum);
extern float func_00113a34(const struct InputCalibration *calibration, int coordinate);
extern void func_00113ab0(struct InputCalibration *calibration);
extern void func_00113afc(const struct InputCalibration *calibration, short *x, short *y,
                         int raw_x, int raw_y);
extern int func_00113bf4(void);
extern void func_00115c40(const volatile struct ButtonRing *ring, struct ButtonSample *samples,
                         int capacity, int *count, long long *previous_time, int *previous_index);
extern int func_00121354(void);
extern void func_00123a64(struct ButtonSample *sample);
extern void func_00123a70(unsigned *held, unsigned *pressed, unsigned *released);
extern struct TouchDeviceState bss_004972d8;
extern void func_00170418(struct PointerState *input);
extern int func_0016ec14(const struct InputMode *mode);
extern int func_001703c4(const struct InputRectangle *rectangle, float x, float y);
extern int func_001e9af8(struct W6ListItem *item, const struct PointerState *pointer);
extern int func_0016f08c(struct TouchMotion *touch);
#ifdef __cplusplus
}
#endif

#endif
