#ifndef GAME_WAVE2_PURE_C_DECLS_H
#define GAME_WAVE2_PURE_C_DECLS_H

struct BoundDisplayObject;
struct DisplayObjectList;
struct GraphicsMutex;
struct ResourceEvent;
struct TransformTarget;
struct WidgetController;

/* [INFERENCE] Shared CAM sleep fallback state (cam_resume_from_sleep / cam_suspend_for_sleep). */
struct ServiceFallbackState {
    unsigned char identifier;
    unsigned char enabled;
};

#ifdef __cplusplus
extern "C" {
#endif

extern struct ServiceFallbackState data_00243044;

/* Accepted C functions promoted from local inline externs */
extern int func_0015e088(unsigned character);
extern int func_0016f9d8(void);
extern int func_0016f9f0(void);
extern int func_0016fa08(void);
extern int func_00170e38(void);
extern void func_0018c5f0(void *dst, const void *src, unsigned size);
extern void func_001c5198(void *storage);
extern void *func_001c5260(void *storage);
extern void func_001dbea8(int enabled);

/* Sibling Wave-2 C declaration */
extern void func_0016e47c(struct WidgetController *controller, int index,
                          const unsigned short *text, int enabled);

/* New functions defined in Deliverable B */
extern int func_0012fad8(struct GraphicsMutex *mutex, unsigned register_address,
                         const void *source, const void *mask, unsigned size);
extern void func_00137adc(const void *input, unsigned input_width,
                          unsigned input_height, void *output,
                          unsigned output_width, unsigned output_height,
                          unsigned flags);
extern struct ResourceEvent *func_0016eea4(
    unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha,
    int layer, int active, int kind,
    float width, float height, float x, float y, float z);
extern void func_00186884(struct DisplayObjectList *object);
extern void func_001c3ac0(struct TransformTarget *const *screen, int index,
                          unsigned value, const unsigned short *text);
extern void *func_001d54b0(void *object);

/* [INFERENCE] Candidate-only 8-byte BoundDisplayObject::screen setter inlined and removed by armlink. */
extern void set_radar_display_screen(struct BoundDisplayObject *object, int index,
                                     unsigned screen);

#ifdef __cplusplus
}
#endif

#endif
