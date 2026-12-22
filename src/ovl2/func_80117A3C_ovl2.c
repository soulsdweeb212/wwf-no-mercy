#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    u16 unk26A;
    s16 unk26C;
    s16 unk26E;
    u8 pad270[0x78];
    s8 unk2E8;
    u8 pad2E9[9];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u8 pad302[6];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Obj;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u16 unk10;
    u16 unk12;
} Key;

typedef struct {
    Key *unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    u16 unk18;
    u8 pad1A[2];
} Evt;
#ifdef TARGET_PC
/* PC: the path record's layout on the PC (port/game_vars_devboot.tsv, D_8014B6B8): x at +8, the step at +0x18, 0x20
 * bytes a record. */
_Static_assert(offsetof(Evt, unk4) == 0x8 && offsetof(Evt, unk14) == 0x18 && sizeof(Evt) == 0x20,
               "Evt follows D_8014B6B8's PC layout");
#endif

void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif

/* func_80117A3C_ovl2 - name: stepWrestlerPath(wrestler, path)
 *
 * Moves a wrestler of the opening by the current step of his path: forward by 4 or 12 units in the direction he
 * faces (step kinds 1 and 2), or, for kind 4, between this step's place and the next one's in proportion to the
 * frames gone (+0x16 of the path record).
 */
void func_80117A3C_ovl2(Obj *arg0, Evt *arg1) {
    f32 m[4][4];
    Key *k = &arg1->unk0[arg1->unk14];
    s32 d = 0;
    s32 n;

    switch (k->unk10 & 7) {
    case 1:
        d = 4;
        break;
    case 2:
        d = 12;
        break;
    case 3:
        break;
    case 4:
        if (k->unk6 < 0) {
            n = arg0->unk2FA - k->unk2;
        } else {
            n = k->unk6;
        }
        if (n > 0) {
            arg1->unk4 = k->unk8 + (k[1].unk8 - k->unk8) * arg1->unk16 / n;
            arg1->unk8 = k->unkA + (k[1].unkA - k->unkA) * arg1->unk16 / n;
            arg1->unkC = k->unkC + (k[1].unkC - k->unkC) * arg1->unk16 / n;
            arg1->unk10 = k->unkE + (k[1].unkE - k->unkE) * arg1->unk16 / n;
        }
        break;
    }
    if (d != 0) {
        func_80035D50(m, 0.0f, arg1->unk10 * (360.0 / 4096), 0.0f, 1.0f, arg1->unk4, arg1->unk8, arg1->unkC);
        func_80038B20(m, 0.0f, 0.0f, d, &arg1->unk4, &arg1->unk8, &arg1->unkC);
    }
}
