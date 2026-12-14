#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x10];
    s32 unk2C;
    char pad30[0x50];
    u16 unk80;
    char pad82[0x8];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    char padA4[0x2];
    s16 unkA6;
    char padA8[0x2B0];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    char pad18[0xA];
    u16 unk22;
    char pad24[0x8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EB77C(Man *, s32, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(Man *, Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
void func_800EE1E4(Man *);
#endif
u16 func_8012C974(Man *, Man *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 and func_8012CA7C */
u16 func_8012C9B0(Man *, Man *, s32, f32, s32, s32);
void func_8012CA7C(Man *, Man *, s32, s32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F980 */
void func_8012F980(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
void func_8013026C(Man *);
s32 func_80130878(Man *, s32);
s32 func_80132E7C(Man *, s32, s32);
void func_80136FBC(Man *, Man *, s32);

/* state 47: the partner of state 46 */
void func_80136AA8(Task *arg0) {
    SLOT_PTR(Man, arg0->unk2C)->unk80 |= 9;
    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        func_8013026C(SLOT_PTR(Man, arg0->unk2C));
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
    case 1:
        func_80136FBC(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), arg0->unk22);
        if (SLOT_PTR(Man, arg0->unk30)->unk9C & 1) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk30), 1), 6);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        } else if (SLOT_PTR(Man, arg0->unk30)->unk9C & 2) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), func_80130878(SLOT_PTR(Man, arg0->unk2C), 0), 6);
            func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0x46, SLOT_PTR(Man, arg0->unk30), 0x47);
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 5;
            SLOT_PTR(Man, arg0->unk30)->unk18 = 2;
            func_800EC990(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 1);
        } else if (SLOT_PTR(Man, arg0->unk30)->unk9C & 4) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 6);
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 3;
        }
        break;
    case 2:
        func_800EE1E4(SLOT_PTR(void, arg0->unk2C));
        func_8012C9B0(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0x1A00);
        break;
    case 3:
        func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0xFFFFE);
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012F848(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 0);
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 4:
        if (func_80132E7C(SLOT_PTR(Man, arg0->unk2C), arg0->unk22, arg0->unk14)) {
            SLOT_PTR(Man, arg0->unk2C)->unk9C |= 0x10;
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            if (SLOT_PTR(Man, arg0->unk30)->unk9C & 0x20) {
                func_8012F848(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 1);
                SLOT_PTR(Man, arg0->unk2C)->unk18++;
            } else {
                func_8012F980(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C)->unkA6, 1);
            }
        }
        func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0xFFFFE);
        break;
    case 5:
        func_8012CA7C(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0, 0);
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012FFF0(SLOT_PTR(void, arg0->unk2C));
            if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 8) {
                func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x31);
                SLOT_PTR(Man, arg0->unk2C)->unk18 = 1;
            } else {
                SLOT_PTR(Man, arg0->unk2C)->unk8A |= 0x10;
                func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x30);
            }
        }
        break;
    }
}
