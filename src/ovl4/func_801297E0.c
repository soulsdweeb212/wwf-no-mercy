#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    char pad0[0x10];
    s8 unk10;
    char pad11[0xF];
    s32 unk20;
} Move;                                  /* 0x24 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x14];
    s32 unk30;
    char pad34[0x4C];
    u16 unk80;
    u16 unk82;
    char pad84[4];
    u16 unk88;
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    char padA4[0x28];
    s16 unkCC;
    char padCE[0x46];
    Vec3 unk114[34];
    char pad2AC[0x48];
    u8 unk2F4;
    char pad2F5[0x1B];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                   /* 0x358 */
typedef struct Task {
    s32 unk0;
    s32 unk4;
    char pad8[0x24];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern u16 D_8014D218[4];
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012BE50 */
s32 func_8012BE50(Vec3 *, s32);
#endif
s32 func_8012C974(Man *, Man *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB760 */
void func_800EB760(Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
void func_8012CA7C(Man *, Man *, s32, s32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F980 */
void func_8012F980(Man *, s32, s32);
#endif

void func_801297E0(Task *arg0) {
    SLOT_PTR(Man, arg0->unk2C)->unk80 |= 1;
    SLOT_PTR(Man, arg0->unk2C)->unk8A |= 0x2000;
    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk30), 1), 2);
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
        /* fallthrough */
    case 1:
        if (!(SLOT_PTR(Man, arg0->unk30)->unk9C & 0x40)) {
            func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
        }
        if (SLOT_PTR(Man, arg0->unk30)->unk9C & 8) {
            func_800EB760(SLOT_PTR(void, arg0->unk30));
            SLOT_PTR(Man, arg0->unk2C)->unk88 |= 4;
            SLOT_PTR(Man, arg0->unk2C)->unk30 = arg0->unk4;
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk2C), 0), 1);
            func_800EB5E0(SLOT_PTR(void, arg0->unk2C), 0x55);
        } else if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012F980(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk30), 1), 3);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 2:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012F980(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk30), 1), 0);
        }
        if (SLOT_PTR(Move, SLOT_PTR(Man, arg0->unk30)->unk310)->unk20 & 0x1000) {
            if (SLOT_PTR(Move, SLOT_PTR(Man, arg0->unk30)->unk310)->unk20 & 0x40000) {
#ifdef TARGET_PC
                /* PC: the same text on more lines, because the handle macros make it longer. */
                s32 corner = func_8012BE50(&SLOT_PTR(Man, arg0->unk2C)
                                               ->unk114[SLOT_PTR(Move, SLOT_PTR(Man, arg0->unk30)->unk310)->unk10], 1);
#else
                s32 corner = func_8012BE50(&arg0->unk2C->unk114[arg0->unk30->unk310->unk10], 1);
#endif
                if (corner != -1 && corner == SLOT_PTR(Man, arg0->unk2C)->unkCC) {
                    SLOT_PTR(Man, arg0->unk30)->unk9C |= 1;
                }
            }
            if (!(SLOT_PTR(Man, arg0->unk30)->unk9C & 0x40)) {
                func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
            }
        } else {
            u16 wall = func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
            if (wall != 0) {
                if (SLOT_PTR(Move, SLOT_PTR(Man, arg0->unk30)->unk310)->unk20 & 0x40000) {
                    if (D_8014D218[SLOT_PTR(Man, arg0->unk30)->unkCC] & wall) {
                        SLOT_PTR(Man, arg0->unk30)->unk9C |= 1;
                    }
                }
            }
        }
        if (SLOT_PTR(Man, arg0->unk30)->unk9C & 2) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk30), 3), 3);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 3:
        if (SLOT_PTR(Man, arg0->unk2C)->unk2F4 != 1 && !(SLOT_PTR(Man, arg0->unk30)->unk9C & 0x40)) {
            func_8012CA7C(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0, 0);
        }
        func_8012F660(arg0, 0x7A00);
        break;
    }
}
