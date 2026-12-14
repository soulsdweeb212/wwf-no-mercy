#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    char pad0[0x20];
    s32 unk20;
} Move;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    char pad82[0x12];
    u16 unk94;
    char pad96[6];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    char padA8[0x24];
    s16 unkCC;
    char padCE[8];
    s16 unkD6;
    char padD8[0x34];
    s32 unk10C;
    char pad110[0x1C];
    Vec3 unk12C;
    char pad138[0x1CC];
    s8 unk304;
    char pad305[3];
    s16 unk308;
    char pad30A[6];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
typedef struct {
    char pad0[0x22];
    u16 unk22;
    char pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern s16 D_8008FA70[][0x224];
extern u8 D_800A5720[][0x224];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0, func_800EB6D4 and func_800EB760 */
void func_800173C0(s32);
void func_800EB6D4(Man *, s32);
void func_800EB760(Man *);
#endif
void func_800EB948(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Man *, s32, s32);
#endif
s32 func_800ED6E8(Man *);
s32 func_800ED9C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4, func_8012CA7C and func_8012E13C */
void func_800EE1E4(Man *);
void func_8012CA7C(Man *, Man *, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
void func_8012F848(Man *, s32, s32);
void func_8012FFF0(Man *);
s32 func_80130878(Man *, s32);
s32 func_80130898(s16, s32);
void func_80131BD0(Man *, Vec3 *);
#endif

void func_80113474(Task *arg0) {
    Vec3 delta;
    s32 n;

    func_8012CA7C(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 0);
    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        if (SLOT_PTR(Man, arg0->unk2C)->unk14 == 0x44) {
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unkA6 + 2, 0);
        } else {
#ifdef TARGET_PC
            /* PC: the N64's statement; unk2C holds the handle of the record. */
            Man *man = SLOT_PTR(Man, arg0->unk2C);
            func_800EC698(man, man->unk304, D_800A5720[man->unk304][man->unk308] + 0x124);
#else
            func_800EC698(arg0->unk2C, arg0->unk2C->unk304, D_800A5720[arg0->unk2C->unk304][arg0->unk2C->unk308] + 0x124);
#endif
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), func_80130878(SLOT_PTR(void, arg0->unk2C), 0), 1);
        }
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
    case 1:
        SLOT_PTR(Man, arg0->unk2C)->unk80 |= 0x140;
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x80) {
            if (SLOT_PTR(Man, arg0->unk30)->unk94 & 1) {
                if (!(SLOT_PTR(Man, arg0->unk30)->unk94 & 2)) {
                    SLOT_PTR(Man, arg0->unk2C)->unk9C = 8;
                    SLOT_PTR(Man, arg0->unk30)->unk9C = 0;
                }
            }
            if (!(SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x1F)) {
                if ((arg0->unk22 & 0x10) || func_800ED9C4()) {
                    SLOT_PTR(Man, arg0->unk2C)->unk9C |= 1;
                    SLOT_PTR(Man, arg0->unk30)->unk9C |= 0x40;
                }
            }
        }
        SLOT_PTR(Man, arg0->unk2C)->unk9C |= 0x80;
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0 || (SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x13)) {
            if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x1F) {
                SLOT_PTR(Man, arg0->unk2C)->unk9C |= 0x20;
                if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x10) {
                    n = 6;
                } else if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 8) {
                    n = 4;
                } else {
                    n = 2;
                }
                if (SLOT_PTR(Man, arg0->unk2C)->unk14 == 0x44) {
                    n += SLOT_PTR(Man, arg0->unk2C)->unkA6;
                } else {
                    n = func_80130878(SLOT_PTR(void, arg0->unk2C), n);
                }
                func_8012F848(SLOT_PTR(Man, arg0->unk2C), n, 6);
                SLOT_PTR(Man, arg0->unk2C)->unk18++;
            }
        }
        break;
    case 2:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA4 == func_80130898(SLOT_PTR(Man, arg0->unk2C)->unkA6, 2)) {
            func_800173C0(1);
        }
        func_800EE1E4(SLOT_PTR(void, arg0->unk2C));
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012FFF0(SLOT_PTR(Man, arg0->unk2C));
            func_800EB760(SLOT_PTR(Man, arg0->unk2C));
            if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x10) {
                func_800ED6E8(SLOT_PTR(Man, arg0->unk2C));
            } else {
                func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 0x30);
            }
        }
        break;
    case 3:
        func_8012ECA0(&SLOT_PTR(Man, arg0->unk2C)->unk12C, &SLOT_PTR(Man, arg0->unk30)->unk12C, &delta);
        delta.y = 0.0f;
        func_80131BD0(SLOT_PTR(Man, arg0->unk2C), &delta);
        func_800EE1E4(SLOT_PTR(void, arg0->unk2C));
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            SLOT_PTR(Man, arg0->unk30)->unkD6 = D_8008FA70[SLOT_PTR(Man, arg0->unk2C)->unk304][SLOT_PTR(Man, arg0->unk2C)->unk308];
            func_8012FFF0(SLOT_PTR(Man, arg0->unk2C));
            if (SLOT_PTR(Move, SLOT_PTR(Man, arg0->unk2C)->unk310)->unk20 & 0x100000) {
                SLOT_PTR(Man, arg0->unk2C)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk2C)->unk10C, 0x800);
            }
            if (func_8012E294(SLOT_PTR(Man, arg0->unk30)->unk10C, SLOT_PTR(Man, arg0->unk2C)->unk10C) < 0) {
                SLOT_PTR(Man, arg0->unk2C)->unkCC = 1;
            } else {
                SLOT_PTR(Man, arg0->unk2C)->unkCC = 3;
            }
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), (SLOT_PTR(Man, arg0->unk2C)->unkCC == 1) ? 0x2FEC : 0x300A, 1);
            func_800EB948(SLOT_PTR(Man, arg0->unk2C), 1);
        }
        break;
    }
}
