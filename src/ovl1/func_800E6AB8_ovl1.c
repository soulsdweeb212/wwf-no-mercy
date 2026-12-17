#include "common.h"

typedef struct {
    u8 pad0[0x264];
    s16 unk264;
    s16 unk266;
    u16 unk268;
    u16 unk26A;
    s16 unk26C;
    u16 unk26E;
    u8 unk270[0x3F];
    u8 unk2AF[0x3F];
    s16 unk2EE;
    s16 unk2F0;
    u8 pad2F2[0xA];
    s16 unk2FC;
    u8 pad2FE[6];
    u16 unk304;
    s32 unk308;
    u8 pad30C[0xC];
} Ent;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AA24 and func_8000B530 */
u16 func_8000AA24(s16, s16);
s32 func_8000B530(s16, s16);
#endif
void func_800148F0(s16, u8 *, s16);
void func_80014D7C(s16, s32);
void func_80014E44(s16, s32);
void func_80017148(s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 and func_80024F84 */
void func_8001AC44(s32, u8 *);
void func_80024F84(s16, s16, s32, s32);
#endif
s32 func_800E6540_ovl1(Ent *, s32);
void func_800E65E8_ovl1(Ent *, s32);
void func_800E6824_ovl1(s32);
void func_800E7C18_ovl1(Ent *);
void func_80110340_ovl2(Ent *);
void func_8011E558_ovl2(Ent *);
void func_8011E5A4_ovl2(Ent *);
extern u8 D_80097FD8;
extern s8 D_800A8970;
extern s32 D_800F6364;
extern s32 D_801056DC;
extern s32 D_801056E0;
extern Ent *D_80106128;

/* func_800E6AB8_ovl1 - name: updateMenuWrestler(index)
 *
 * Once a frame for menu wrestler index (while D_800F6364 is 0): finishes a pending reload in three steps (+0x2FC: 2
 * calls func_800E7C18_ovl1, then func_80014D7C(index, 0) and (index, 1)); otherwise takes the wanted id and costume
 * (+0x268, +0x26E), and when they changed rebuilds him: his looks (func_8001AC44 from the record of id and costume,
 * +0x31), or the special cases of overlay 2 (func_8011E558_ovl2, func_8011E5A4_ovl2, func_80110340_ovl2) by
 * D_801056E0, then his model (func_80024F84, func_800148F0, func_80017148).
 *
 * Worth knowing:
 *   - The calls into overlay 2 run only in the screens that set D_801056E0 to -0xC or -6 (inferred: overlay 2 is
 *     loaded there).
 */
void func_800E6AB8_ovl1(s32 arg0) {
    Ent *p = &D_80106128[arg0];
    s32 changed = 0;
    s32 on = 1;

    if (D_800F6364 != 0) {
        return;
    }
    if (p->unk2FC != 0) {
        D_800F6364 = 1;
        switch (--p->unk2FC) {
        case 2:
            func_800E7C18_ovl1(p);
            break;
        case 1:
            func_80014D7C(arg0, 0);
            break;
        case 0:
            func_80014D7C(arg0, 1);
            break;
        }
        if (p->unk2FC == 0) {
            p->unk266 = p->unk264;
        }
        return;
    }
    if (D_801056E0 == -0x13) {
        return;
    }
    p->unk264 = p->unk268;
    p->unk26A = p->unk26E;
    if (D_801056E0 < -0xC) {
        if (arg0 == 0 || D_80097FD8 == 2) {
            if (D_801056DC & 3) {
                on = 1;
            } else {
                on = 0;
            }
            changed = func_800E6540_ovl1(p, on);
        }
    } else if (D_801056E0 == -2 || D_801056E0 == -1 || D_801056E0 == -8 || D_801056E0 == -7) {
        on = 0;
    }
    if (p->unk266 != p->unk264 || ((p->unk26C != (p->unk26A & 3)) | (changed != 0)) || (p->unk304 & 1)) {
        p->unk266 = -1;
        p->unk26C = p->unk26A & 3;
        if (p->unk264 >= 0) {
            if (p->unk26A & 0x4000) {
                func_8011E558_ovl2(p);
            } else if (D_801056E0 == -0xC) {
                func_8011E5A4_ovl2(p);
            } else if (D_801056E0 == -6) {
                func_80110340_ovl2(p);
            } else if (D_801056E0 >= -0xC || (p->unk304 & 1)) {
                if (!(p->unk304 & 2)) {
                    p->unk304 &= ~1;
                    func_8001AC44(func_8000B530(p->unk264, p->unk26C) + 0x31, p->unk2AF);
                    p->unk2F0 = func_8000AA24(p->unk264, p->unk26C);
                }
            }
            func_800E65E8_ovl1(p, on);
            p->unk2EE = p->unk2F0;
        }
        p->unk308 = 0x80;
        func_80014E44(arg0, 0x80);
        func_800E6824_ovl1(arg0);
        if (p->unk264 >= 0) {
            func_80024F84(arg0, arg0, -1, 0);
            D_800A8970 = 0;
            func_800148F0(arg0, p->unk270, p->unk2EE);
            func_80017148(arg0, p->unk264);
            if (D_80097FD8 == 2) {
                p->unk2FC = 2;
            } else {
                p->unk2FC = 3;
            }
        }
    }
}
