#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x44];
    s32 unk60;
    char pad64[0x38];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[0x24];
    s16 unkCC;
    char padCE[0x22];
    u8 unkF0;
    char padF1[0x1B];
    s32 unk10C;
    char pad110[0x178];
    Vec3 unk288;
    char pad294[0xC4];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x20];
    u16 unk24;
    char pad26[6];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern u16 D_80159250[];
extern s32 D_8014D1D8[];
s32 func_8011BF68(Man *, Man *, u16 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_80132EEC */
s32 func_8012E13C(s32, s32);
s32 func_80132EEC(u16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 and func_80131BD0 */
void func_8012EAC4(s32, f32, Vec3 *);
void func_80131BD0(Man *, Vec3 *);
#endif
s32 func_8011C3E4(Man *, Man *, u16);
s32 func_8011C510(Man *, Man *);
void func_8012F660(Task *, s32);

void func_8011BAC4(Task *arg0) {
    s32 anim;

    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        if (SLOT_PTR(Man, arg0->unk2C)->unk14 == 0x11) {
            SLOT_PTR(Man, arg0->unk2C)->unkCC = SLOT_PTR(Man, arg0->unk30)->unk60;
        } else {
            SLOT_PTR(Man, arg0->unk2C)->unkCC = SLOT_PTR(Man, arg0->unk2C)->unk60;
        }
        D_80159250[arg0->unk0] = arg0->unk24;
        if (func_8011BF68(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), &D_80159250[arg0->unk0])) {
            SLOT_PTR(Man, arg0->unk2C)->unk9C |= 1;
        }
        anim = (SLOT_PTR(Man, arg0->unk2C)->unk14 == 0x11) ? 0x2EE8 : 0x2EF8;
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 1) {
            anim += 8;
        }
        func_8012F848(SLOT_PTR(Man, arg0->unk2C), anim, 2);
        func_80134420(SLOT_PTR(Man, arg0->unk2C), NULL, D_80159250[arg0->unk0]);
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        break;
    case 1:
        func_801356A4(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30));
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
#ifdef TARGET_PC
            /* PC: the N64's statement; unk2C holds the handle of the record. */
            Man *man = SLOT_PTR(Man, arg0->unk2C);
            man->unk10C = func_8012E13C(man->unk10C, (man->unk9C & 1) ? 0x400 : -0x400);
#else
            arg0->unk2C->unk10C = func_8012E13C(arg0->unk2C->unk10C, (arg0->unk2C->unk9C & 1) ? 0x400 : -0x400);
#endif
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unkA6 + 2, 1);
#ifdef TARGET_PC
            /* PC: the N64's statement, with the record's address in man (above). */
            func_8012EAC4(D_8014D1D8[func_80132EEC(D_80159250[arg0->unk0])], func_80131C40((void *)man, 0x40),
                          &man->unk288.x);
#else
            func_8012EAC4(D_8014D1D8[func_80132EEC(D_80159250[arg0->unk0])], func_80131C40(arg0->unk2C, 0x40), &arg0->unk2C->unk288);
#endif
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 2:
        func_80131BD0(SLOT_PTR(Man, arg0->unk2C), &SLOT_PTR(Man, arg0->unk2C)->unk288);
        func_80131BD0(SLOT_PTR(Man, arg0->unk30), &SLOT_PTR(Man, arg0->unk2C)->unk288);
        switch (func_8011C3E4(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), D_80159250[arg0->unk0])) {
        case 0:
            break;
        case 1:
            SLOT_PTR(Man, arg0->unk2C)->unk9C |= 2;
            break;
        default:
            SLOT_PTR(Man, arg0->unk2C)->unk9C |= 4;
            break;
        }
        if (func_8011C510(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30))) {
            SLOT_PTR(Man, arg0->unk2C)->unk9C |= 4;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 2) {
            if (!(SLOT_PTR(Man, arg0->unk30)->unkF0 & 4)) {
                func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unkA6 + 2, 3);
                SLOT_PTR(Man, arg0->unk2C)->unk18++;
                break;
            }
            SLOT_PTR(Man, arg0->unk2C)->unk9C &= ~2;
            SLOT_PTR(Man, arg0->unk2C)->unk9C |= 4;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 4) {
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unkA6 + 4, 3);
            SLOT_PTR(Man, arg0->unk2C)->unk18 += 2;
        }
        break;
    case 3:
        func_8012F660(arg0, 0x80);
        break;
    case 4:
        func_8012F660(arg0, 0x200);
        break;
    }
}
