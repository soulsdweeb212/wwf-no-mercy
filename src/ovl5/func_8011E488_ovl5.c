#include "common.h"

typedef struct { s16 image; s16 time; } Frame;
typedef struct { Frame *frames; s32 unk4; s32 unk8; } Face;

#ifdef TARGET_PC
/* PC: the definitions' types of func_801409D4_ovl5 (its two values are pointer-wide integers) and func_8013FAC8_ovl5
 * (the picture's id is an s16), which group D's section of port_decls.h declares the same. port_decls.h declares
 * D_800F50CC (PictureShow[58]). */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
void func_8013FAC8_ovl5(s32 layer, s32 index, s16 file);
#else
s32 func_801409D4_ovl5();
void func_8013FAC8_ovl5(s32, s32, s32);
extern Face D_800F50CC[];
#endif
extern s16 D_80147988;
extern s16 D_80150302;
extern s16 D_80150304;
extern s16 D_80150306;
extern u8 D_80150308;
extern s32 D_8015030C;

void func_8011E488_ovl5(s16 arg0) {
    Frame *frames;
    s16 next;

    if (arg0 == -1) {
        D_80147988 = -1;
        func_801409D4_ovl5(3, 0, 0, 0x80, 0, 0);
        func_801409D4_ovl5(3, 1, 0, 0x80, 0, 0);
        func_801409D4_ovl5(3, 2, 0, 0x80, 0, 0);
        return;
    }
#ifdef TARGET_PC
    /* PC: PictureShow's frames are the pairs of s16 (a picture's id and its time) that Frame names. */
    frames = (Frame *)D_800F50CC[arg0].frames;
#else
    frames = D_800F50CC[arg0].frames;
#endif
    if (arg0 != D_80147988) {
        D_8015030C = -20000;
        if (arg0 == 0) {
            func_8013FAC8_ovl5(3, 0, 0x496A);
            func_801409D4_ovl5(3, 0, 7, 0x7F, 0, 0);
            func_801409D4_ovl5(3, 0, 0, 5, ++D_8015030C, 0);
        } else {
            D_80147988 = arg0;
            D_80150302 = 0;
            D_80150304 = 1;
            D_80150308 = 2;
            D_80150306 = frames[0].time & 0x7FFF;
            next = frames[1].image;
            func_8013FAC8_ovl5(3, 0, frames[0].image);
            if (next == -1) {
                D_80150304 = 0;
            }
            func_8013FAC8_ovl5(3, 1, frames[D_80150304].image);
            func_801409D4_ovl5(3, 2, 0, 0x80, 0, 0);
            func_801409D4_ovl5(3, 0, 0, 5, ++D_8015030C, 0);
            func_801409D4_ovl5(3, 1, 0, 5, ++D_8015030C, 0);
            if (frames[D_80150302].time & 0x8000) {
                func_801409D4_ovl5(3, 0, 0xF, D_80150306, 0, 0);
            }
        }
    }
    if (arg0 != 0) {
        if (--D_80150306 == 0) {
            D_80150302 = D_80150304;
            D_80150304++;
            D_80150306 = frames[D_80150302].time & 0x7FFF;
            next = frames[D_80150304].image;
            if (next == -1) {
                D_80150304 = frames[D_80150304].time;
            }
            D_8015030C = -20000;
            func_8013FAC8_ovl5(3, D_80150308, frames[D_80150304].image);
            func_801409D4_ovl5(3, D_80150308, 0, 5, D_8015030C + 1, 0);
            if (++D_80150308 > 2) {
                D_80150308 = 0;
            }
            func_801409D4_ovl5(3, D_80150308, 0, 0x80, 0, 0);
            if (frames[D_80150302].time & 0x8000) {
                if (D_80150308 < 2) {
                    func_801409D4_ovl5(3, D_80150308 + 1, 0xF, D_80150306, 0, 0);
                } else {
                    func_801409D4_ovl5(3, 0, 0xF, D_80150306, 0, 0);
                }
            }
            if (D_80150308 < 2) {
                func_801409D4_ovl5(3, D_80150308 + 1, 10, ++D_8015030C, 0, 0);
            } else {
                func_801409D4_ovl5(3, 0, 10, ++D_8015030C, 0, 0);
            }
        }
    }
}
