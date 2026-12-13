#include "common.h"

typedef struct {
    u8 p0[4]; s32 unk4;
    u8 p8[4]; u16 unkC; u16 unkE; u16 unk10;
    u8 p12[0x24 - 0x12]; s32 unk24;
    u8 p28[0x48 - 0x28]; s32 unk48;
    u8 p4C[0x52 - 0x4C]; s16 unk52;
} A6F0;
typedef struct { u8 p0[0x98]; u16 unk98; } Obj;
typedef struct { s32 a, b, c; } V3i;
extern A6F0 *D_8015A6F0;
extern Obj *D_8016B8E8;
extern V3i D_8014D1A8[];
extern u16 D_8014D228[];
extern f64 D_801504D8;
extern f32 D_80159674[];
extern void func_800FCEB4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
extern f32 func_8012EA74(void *, void *);
#endif

void func_80108E28(void) {
    A6F0 *p;
    s32 a2;
    u16 v;

    p = D_8015A6F0;
    a2 = p->unk52;
    switch (p->unk4) {
    case 0:
        v = D_8014D228[a2] | 4;
        p->unk10 = v;
        p->unkC = v;
        D_8015A6F0->unk4++;
        break;
    case 1:
        if (p->unk48 != 0xF) {
            func_800FCEB4(0);
            break;
        }
        switch (p->unk24) {
        case 2:
            break;
        case 1:
            if (func_8012EA74(&D_8014D1A8[a2], D_80159674) < D_801504D8) {
                D_8015A6F0->unk4++;
            } else {
                D_8015A6F0->unkC = D_8015A6F0->unk10;
            }
            break;
        case 0x2A:
            p->unkC = p->unk10;
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 2:
        switch (p->unk24) {
        case 1:
            if (p->unk48 == 0xF) {
                p->unkC = D_8014D228[a2];
                if (D_8016B8E8->unk98 & D_8014D228[a2]) {
                    p->unkE = 0x8000;
                }
            } else {
                func_800FCEB4(0);
            }
            break;
        case 0x1B:
            p->unk4 = 3;
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
