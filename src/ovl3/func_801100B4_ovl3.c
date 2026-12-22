#include "common.h"

typedef struct Game {
    char pad0[0x104];
    s32 unk104;
    char pad108[0xA];
    s16 unk112;
} Game;
typedef struct S800A4038 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} S800A4038;
typedef struct S800A8958 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} S800A8958;
typedef struct S800A5FB8 {
    char pad0[0x70];
    s32 unk70;
    s32 unk74;
    s32 unk78;
} S800A5FB8;
typedef struct S8009ED0C {
    char pad0[4];
    s16 unk4;
} S8009ED0C;
typedef struct S800A945C {
    char pad0[0xC];
    u8 unkC;
} S800A945C;

extern S8009ED0C D_8009ED0C;
extern S800A4038 D_800A4038;
extern S800A5FB8 D_800A5FB8;
extern S800A8958 D_800A8958;
extern S800A945C D_800A945C;
extern Game D_800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010AD10_ovl3 */
s32 func_8010AD10_ovl3(s32);
#endif
s32 func_8010ADC4_ovl3(u32);
s32 func_8010ADF4_ovl3(u32);

void func_801100B4_ovl3(s32 arg0) {
    if ((D_800A9478.unk104 & 0x80000) && D_800A9478.unk112 == 2) {
        if (arg0 != 0) {
            if (D_800A9478.unk104 & 2) {
                D_800A4038.unk0 = D_800A4038.unk8;
                D_800A8958.unk0 = D_800A8958.unk8;
                D_800A4038.unk4 = D_800A4038.unkC;
                D_800A8958.unk4 = D_800A8958.unkC;
                D_800A5FB8.unk70 = D_800A5FB8.unk78;
            } else {
                D_800A4038.unk0 = D_800A4038.unk4;
                D_800A8958.unk0 = D_800A8958.unk4;
                D_800A5FB8.unk70 = D_800A5FB8.unk74;
            }
        }
    } else if (D_800A9478.unk104 & 2) {
        D_800A4038.unk0 = func_8010ADC4_ovl3(arg0 * 2);
        D_800A8958.unk0 = func_8010ADF4_ovl3(arg0 * 2);
        D_800A4038.unk4 = func_8010ADC4_ovl3(arg0 * 2 + 1);
        D_800A8958.unk4 = func_8010ADF4_ovl3(arg0 * 2 + 1);
        D_800A5FB8.unk70 = func_8010AD10_ovl3(arg0 * 2);
    } else {
        D_800A4038.unk0 = func_8010ADC4_ovl3(arg0);
        D_800A8958.unk0 = func_8010ADF4_ovl3(arg0);
        D_800A5FB8.unk70 = func_8010AD10_ovl3(arg0);
        D_800A4038.unk4 = 0;
    }
    D_8009ED0C.unk4 = D_800A945C.unkC;
}
