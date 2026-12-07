#ifndef GAME_HWR_IMAGE_H
#define GAME_HWR_IMAGE_H

/* [INFERENCE] PUX HWR 2.0.1 secondary/radical dictionary header pointed to by
 * HwrImage.table (+0x30) and published into data_00243858 by func_0014db64. */
struct HwrDictTable {
    unsigned short count;
    unsigned short max_strokes;
    const void *ptr04;
    const void *ptr08;
    const unsigned int *table;
};

/* [INFERENCE] PUX HWR 2.0.1 dictionary image header bound into data_00243854. */
struct HwrImage {
    unsigned short count;
    unsigned char reserved02[0x22];
    const unsigned char *entries;
    unsigned char reserved28[0x08];
    struct HwrDictTable *table;
};

struct HwrImageSource {
    struct HwrImage *image;
    unsigned option_a;
    unsigned option_b;
};
struct HwrOutputState {
    unsigned short mode, reserved02;
    int count;
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct HwrOutputState data_00243818;
extern unsigned char *data_00243890;
extern struct HwrImage *data_00243854;
extern int func_0014a988(unsigned width, unsigned height, struct HwrImage *image);
extern int func_0014a98c(unsigned width, unsigned height, struct HwrImage *image);
extern int func_0014c360(unsigned short width, unsigned short height,
                         unsigned limit_a, unsigned limit_b,
                         struct HwrImageSource source);
extern void func_0014f7ec(void);
extern void func_0014a9dc(unsigned flags);
#ifdef __cplusplus
}
#endif

#endif
