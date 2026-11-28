#include "common.h"

typedef struct {
    u8 p0[0x10]; s32 f10; u8 p14[8]; u32 f1c; u8 p20[0x58]; s32 f78;
    u8 p7c[0x22]; s16 f9e; u16 fa0; u8 pa2[0xe]; s16 fb0; u8 pb2[9];
    u8 fbb, fbc, fbd, fbe; u8 pbf[5]; u8 fc4;
} Snd;
extern s32 D_80052E70;
extern u8 *D_8008D288;
extern s32 D_8008D298;
extern u16 D_8008D29C;
extern u16 D_8008D29E;
extern void func_8002DF90(void *, int);
extern void func_8002E0B0(void *, s16, s32);

void func_80028888(Snd *a, int idx) {
    u32 v;
    v = (u32)(a->fbc * a->fc4 * a->fbb * a->f9e) >> 13;
    if (v > 0x7FFF) v = 0x7FFF;
    v = v * (a->f78 == 0 ? D_8008D29E : D_8008D29C);
    v >>= 15;
    if (a->f10 != -1) v = (v * a->f10) / a->f1c;
    if (v != a->fa0) {
        a->fa0 = v;
        func_8002E0B0(D_8008D288 + idx * 0x1C, v, D_8008D298);
    }
    v = (a->fbd * a->fb0 >> 7) & 0x7F;
    if (v != a->fbe) {
        a->fbe = v;
        if (D_80052E70 != 0) v = 0x40;
        func_8002DF90(D_8008D288 + idx * 0x1C, v & 0xFF);
    }
}
