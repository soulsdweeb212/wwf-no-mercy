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

extern s32 D_80097EC0;
extern u16 D_80144B80[];
extern u16 D_80144B88[];
extern u16 D_80144B90[];
extern Image D_80153730[];
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_80157F60[][3];
#endif
extern s8 D_801589B0[][3];
extern s16 D_801594DC;

void func_8000FA54(Model *, Image *, f32, f32);
s32 func_80131BA0(void);

void func_800E0A0C(s16 *arg0) {
    u32 i;
    u32 j;
    u32 count;
    s16 n;
    s16 x;
    s16 y;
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
        return;
    }
    if (D_80097EC0 & 0x4000) {
        count = 4;
    } else {
        count = (D_80097EC0 & 0x8000) ? 3 : 2;
    }
    for (i = 0; i < count; i++) {
        n = arg0[i];
        if (n >= 0) {
            if (n >= 100) {
                n = 99;
            }
            if (D_80097EC0 & 0x4000) {
                x = D_80144B80[i];
                y = D_80144B90[i];
            } else if (D_80097EC0 & 0x8000) {
                x = D_80144B80[i];
                y = D_80144B88[i];
            } else {
                x = D_80144B80[i * 2];
                y = D_80144B88[1];
            }
            for (j = 0; j < 2; j++) {
                digit = n % 10;
                if (D_801589B0[i][j] != digit) {
                    D_801589B0[i][j] = digit;
                    func_8000FA54(&D_80157F60[i][j], &D_80153730[digit], x, y);
                }
                n /= 10;
                x -= 14;
            }
            for (j = 0; j < 2; j++) {
#ifdef TARGET_PC
                D_80157F60[i][j].work->key &= ~0x80;
#else
                *D_80157F60[i][j].flags &= ~0x80;
#endif
            }
        } else {
            for (j = 0; j < 2; j++) {
#ifdef TARGET_PC
                D_80157F60[i][j].work->key |= 0x80;
#else
                *D_80157F60[i][j].flags |= 0x80;
#endif
            }
        }
    }
}
