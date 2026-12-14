#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's SceneNode, whose addresses take 8 bytes each */
typedef SceneNode Model;
#else
typedef struct {
    u8 pad0[0x14];
    u32 *flags;
    u8 pad18[0xDC - 0x18];
} Model;
#endif

#ifdef TARGET_PC /* on PC, port.h's SpritePair: the two addresses take 8 bytes each */
typedef SpritePair Image;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Image;
#endif

extern Image D_80153730[];
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_80157F60[][3];
#endif
extern s8 D_801589B0[];
extern s16 D_801594DC;

void func_8000FA54(Model *, Image *, f32, f32);
s32 func_80131BA0(void);

void func_800E0D20(s16 arg0) {
    u32 i;
    u32 j;
    s16 n = arg0;
    s16 x;
    s8 digit;

    if (func_80131BA0() || D_801594DC == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
#ifdef TARGET_PC
                D_80157F60[i][j].work->key |= 0x80;
#else
                *D_80157F60[i][j].flags |= 0x80;
#endif
            }
        }
    } else if (arg0 >= 0) {
        if (arg0 >= 1000) {
            n = 999;
        }
        x = 0xF3;
        for (j = 0; j < 3; j++) {
            digit = n % 10;
            if (D_801589B0[j] != digit) {
                D_801589B0[j] = digit;
                func_8000FA54(&D_80157F60[0][j], &D_80153730[digit], x, 18.0f);
            }
            x -= 14;
            n /= 10;
        }
        for (j = 0; j < 3; j++) {
#ifdef TARGET_PC
            D_80157F60[0][j].work->key &= ~0x80;
#else
            *D_80157F60[0][j].flags &= ~0x80;
#endif
        }
    } else {
        for (j = 0; j < 3; j++) {
#ifdef TARGET_PC
            D_80157F60[0][j].work->key |= 0x80;
#else
            *D_80157F60[0][j].flags |= 0x80;
#endif
        }
    }
}
