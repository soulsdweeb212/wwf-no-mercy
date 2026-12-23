#include "common.h"

typedef struct {
    char pad0[0x2E8];
    u8 unk2E8;
} Man;

typedef struct List {
    s32 unk0;
    struct List *unk4;
} List;

typedef struct {
    char pad0[0xE];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    List *unk18;
    char pad1C[0x41E];
    s16 unk43A;
    char pad43C[0x80];
    Man *unk4BC;
    char pad4C0[0x1C];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;

s32 func_801458A0_ovl5(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
void func_80114E50_ovl5(s32, u8 *, s32, s16 *);
extern s32 D_8015040C;

void func_801151E0_ovl5(Scene *arg0) {
    u8 buf[0x20];
    s32 old;

    if (D_8015040C > 0) {
        D_8015040C--;
        if (D_8015040C == 0) {
            func_80114E50_ovl5(func_801458A0_ovl5(6), buf, arg0->unk4DC, arg0->unk4E0);
            arg0->unk4BC->unk2E8 = buf[0];
        }
    }
    old = func_801458A0_ovl5(6);
    if (arg0->unk16 & 0x800) {
        func_801458A0_ovl5(0);
    }
    if (arg0->unk16 & 0x400) {
        func_801458A0_ovl5(1);
    }
    if (arg0->unk16 & 8) {
        func_801458A0_ovl5(2);
    }
    if (arg0->unk16 & 4) {
        func_801458A0_ovl5(3);
    }
    if (old != func_801458A0_ovl5(6)) {
        D_8015040C = 0xA;
    }
    if (arg0->unkE & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        func_80114E50_ovl5(func_801458A0_ovl5(6), buf, arg0->unk4DC, arg0->unk4E0);
        arg0->unk43A = buf[0];
        arg0->unk18 = arg0->unk18->unk4;
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        arg0->unk18 = arg0->unk18->unk4;
    }
}
