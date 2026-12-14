#include "common.h"

typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x8];
    s32 unk14;
    char pad18[0x68];
    u16 unk80;
    u16 unk82;
    char pad84[0x8];
    u16 unk8C;
    char pad8E[0x6];
    u16 unk94;
    char pad96[0x8];
    s16 unk9E;
    s16 unkA0;
    char padA2[0x47];
    u8 unkE9;
    char padEA[0x2];
    u8 unkEC;
    char padED[0x8];
    u8 unkF5;
    char padF6[0x1C2];
    f32 unk2B8;
    char pad2BC[0x9C];
} Man;                                  /* 0x358 */
typedef struct Task {
    char pad0[0x20];
    u16 unk20;
    u16 unk22;
    char pad24[0x8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern Man D_80159990[];
extern u8 D_80162A80;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
void func_800EB77C(Man *, s32, Man *, s32);
s32 func_800EB970(Man *, Man *, f32, s32 *, s32);
s32 func_8013F2B4(Task *);
void func_80141880(Man *, s32);
s32 func_80142B28(Task *);

/* button 2: items, the tag and leaving the ring */
s32 func_8013EE00(Task *arg0) {
    s32 i;

    if (arg0->unk20 & 2) {
        if (SLOT_PTR(Man, arg0->unk2C)->unkE9 & 4) {
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unkA0 != -1 && i != SLOT_PTR(Man, arg0->unk2C)->unk9E && (D_80159990[i].unkE9 & 0x10)
                    && !(D_80159990[i].unk8C & 0x800)) {
                    break;
                }
            }
            if (i == 4) {
                for (i = 0; i < 4; i++) {
                    if (D_80159990[i].unkA0 != -1 && i != SLOT_PTR(Man, arg0->unk2C)->unk9E && (D_80159990[i].unkE9 & 0x10)) {
                        D_80159990[i].unk94 |= 0x200;
                    }
                }
                func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0xA9);
                return 1;
            }
        }
        if (func_80142B28(arg0)) {
            return 1;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & SLOT_PTR(Man, arg0->unk30)->unk82 & 0x3C5) {
            if (SLOT_PTR(Man, arg0->unk2C)->unkE9 & 4) {
                if ((SLOT_PTR(Man, arg0->unk30)->unk8C & 0x800) && (SLOT_PTR(Man, arg0->unk30)->unkE9 & 0x10)
                    && func_800EB970(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 200.0f, NULL, 0)) {
                    SLOT_PTR(Man, arg0->unk30)->unk94 |= 0x200;
                    func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                    func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0xA9);
                    return 1;
                }
                if (func_8013F2B4(arg0)) {
                    return 1;
                }
            }
            if ((SLOT_PTR(Man, arg0->unk30)->unk80 & 8) && !(SLOT_PTR(Man, arg0->unk30)->unk80 & 1)
                && func_800EB970(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 100.0f, NULL, 0)) {
                func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0x36, SLOT_PTR(Man, arg0->unk30), 0x37);
                return 1;
            }
            if (SLOT_PTR(Man, arg0->unk30)->unk14 == 0x32 && SLOT_PTR(Man, arg0->unk2C)->unk2B8 < 85.0) {
                func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0x97, SLOT_PTR(Man, arg0->unk30), 0x98);
                return 1;
            }
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk82 & SLOT_PTR(Man, arg0->unk30)->unk82 & 1) {
#ifdef TARGET_PC
            /* PC: the N64's statement; with the handle macros it needs more than one line. */
            if ((SLOT_PTR(Man, arg0->unk30)->unkEC & 1) && !(SLOT_PTR(Man, arg0->unk30)->unkEC & 2)
                && SLOT_PTR(Man, arg0->unk2C)->unk2B8 < 120.0) {
#else
            if ((arg0->unk30->unkEC & 1) && !(arg0->unk30->unkEC & 2) && arg0->unk2C->unk2B8 < 120.0) {
#endif
                func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0x3C, SLOT_PTR(Man, arg0->unk30), 0x3D);
                return 1;
            }
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unkE9 & 4) {
            if ((SLOT_PTR(Man, arg0->unk30)->unk8C | D_80159990[SLOT_PTR(Man, arg0->unk30)->unk8].unk8C) & 0x3000) {
                if (SLOT_PTR(Man, arg0->unk30)->unk8C & 0x3000) {
                    if (SLOT_PTR(Man, arg0->unk30)->unk8C & 0x1000) {
                        SLOT_PTR(Man, arg0->unk30)->unk94 |= 0x400;
                    } else {
                        D_80159990[SLOT_PTR(Man, arg0->unk30)->unk8].unk94 |= 0x400;
                    }
                } else {
                    if (D_80159990[SLOT_PTR(Man, arg0->unk30)->unk8].unk8C & 0x1000) {
                        D_80159990[SLOT_PTR(Man, arg0->unk30)->unk8].unk94 |= 0x400;
                    } else {
                        SLOT_PTR(Man, arg0->unk30)->unk94 |= 0x400;
                    }
                }
                func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0xA9);
                func_800173C0(1);
                return 1;
            }
#ifdef TARGET_PC
            /* PC: the N64's statement; with the handle macros it needs more than one line. */
            if ((arg0->unk22 & 2) && (D_80162A80 & 1) && (SLOT_PTR(Man, arg0->unk2C)->unk82 & 1)
                && (SLOT_PTR(Man, arg0->unk30)->unk82 & 0x3C4)
#else
            if ((arg0->unk22 & 2) && (D_80162A80 & 1) && (arg0->unk2C->unk82 & 1) && (arg0->unk30->unk82 & 0x3C4)
#endif
                && (SLOT_PTR(Man, arg0->unk30)->unkE9 & 0x10)) {
                func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0xA8);
                return 1;
            }
            if (!(SLOT_PTR(Man, arg0->unk2C)->unkF5 & 1) && (SLOT_PTR(Man, arg0->unk2C)->unk82 & 0x3C5)) {
                func_80141880(SLOT_PTR(Man, arg0->unk2C), 0);
                func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0x1B);
                SLOT_PTR(Man, arg0->unk2C)->unkF5 = 1;
                return 1;
            }
        }
    }
    return 0;
}
