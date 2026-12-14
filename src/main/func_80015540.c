#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    char padC[0xC];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    char pad30[0xC];
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    char pad48[0x7C - 0x48];
} Joint;
#ifdef TARGET_PC
typedef SceneNode Bone; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct {
    char pad0[0x18];
    u8 unk18;
    char pad19[3];
    char unk1C[0x40];
    char unk5C[0x80];
} Bone;
#endif

extern u8 D_8004804C[];
extern u8 D_80048074[];
extern f32 D_80048088[];
extern f64 D_80055C80;
extern u8 D_80076260[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern Bone D_80091CC0[][28];
#endif
extern u8 D_80097FD8;
#ifdef TARGET_PC
/* PC: D_800A1160 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1160 ((Joint (*)[23])(D_800A1130 + 0x30))
#else
extern Joint D_800A1160[][23];
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(void *, void *, void *);
#endif
f32 func_800055D8(f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(void *, f32, f32, f32);
#endif
void func_80010FD4(void *, f32);
void func_800111F4(void *, f32, f32, f32, f32 *, f32 *);
s16 func_800147DC(f32, f32);
f32 sqrtf(f32);
void func_80038A00(void *, f32, f32, f32);
#ifdef TARGET_PC
/* PC: the types of the definition (src/ovl4/func_8012DDD8.c), whose third parameter is a pointer; the call passes 0,
 * a null pointer. The PC program links overlay 4 in, so the call reaches it by name. */
f32 func_8012DDD8(f32, f32, void *);
#else
f32 func_8012DDD8(f32, f32, s32);
#endif

void func_80015540(Bone *arg0, s16 n, f32 arg2, f32 arg3) {
    u32 j;
    u8 k;
    u8 s;
    f32 y;
    f32 ang;
    f32 mtx1[16];
    f32 mtx2[16];
    f32 x;
    f32 z;
    Bone *b;
    void *t;

    b = D_80091CC0[n];
    for (j = 1; j < 20; j++) {
        k = D_8004804C[j];
        if (k != 0 && D_80076260[n] != 0) {
            switch (k) {
            case 2:
                x = D_800A1160[n][j].unk3C;
                z = D_800A1160[n][j].unk44;
                break;
            case 4:
                x = D_800A1160[n][3].unk3C;
                z = D_800A1160[n][3].unk44;
                break;
            case 3:
#ifdef TARGET_PC
                func_800111F4(b[j].world, D_800A1160[n][j].unk18, D_800A1160[n][j].unk1C, D_800A1160[n][j].unk8, &x,
                              &z);
#else
                func_800111F4(b[j].unk5C, D_800A1160[n][j].unk18, D_800A1160[n][j].unk1C, D_800A1160[n][j].unk8, &x, &z);
#endif
                x = -x;
                break;
            case 1:
#ifdef TARGET_PC
                func_800111F4(b[j].world, D_800A1160[n][j].unk0, D_800A1160[n][j].unk1C, D_800A1160[n][j].unk20, &x,
                              &z);
#else
                func_800111F4(b[j].unk5C, D_800A1160[n][j].unk0, D_800A1160[n][j].unk1C, D_800A1160[n][j].unk20, &x, &z);
#endif
                x = -x;
                break;
            }
            z -= D_800A1160[n][j].unk2C;
            x -= D_800A1160[n][j].unk24;
            ang = func_800055D8(z, x) * D_80055C80;
            s = (u32)(sqrtf(x * x + z * z) * D_80048088[j]);
            if (s < D_80048074[j]) {
                s = D_80048074[j];
            }
            if (D_80097FD8 == 1) {
                if (func_800147DC(D_800A1160[n][j].unk24, D_800A1160[n][j].unk2C) != 0 || func_8012DDD8(D_800A1160[n][j].unk24, D_800A1160[n][j].unk2C, 0) != 0.0f) {
                    y = arg2;
                } else {
                    y = arg3;
                }
            } else if (D_80097FD8 == 2) {
                y = arg3;
                if (func_800147DC(D_800A1160[n][j].unk24, D_800A1160[n][j].unk2C) != 0) {
                    y = arg2;
                }
            } else {
                if (func_800147DC(D_800A1160[n][j].unk24, D_800A1160[n][j].unk2C) != 0 && arg2 - 20.0f <= D_800A1160[n][j].unk28) {
                    y = arg2;
                } else {
                    y = arg3;
                }
            }
            arg0[j].unk18 = b[j].unk18;
            func_80038A00(mtx1, (f32)s * 0.015625, 1.0f, (f32)D_80048074[j] * 0.015625);
            func_80010FD4(mtx2, ang);
#ifdef TARGET_PC
            t = arg0[j].local;
            /* PC: the prototype in port_decls.h takes f32 [4][4]; this file keeps its matrices as f32 [16]. */
            func_80001E08((f32 (*)[4])mtx1, (f32 (*)[4])mtx2, (f32 (*)[4])t);
#else
            t = arg0[j].unk1C;
            func_80001E08(mtx1, mtx2, t);
#endif
            func_80010FC4(t, -D_800A1160[n][j].unk24, y, D_800A1160[n][j].unk2C);
        } else {
            arg0[j].unk18 |= 0x80;
        }
    }
}
