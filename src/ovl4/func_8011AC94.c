#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Wall Wall;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[8];
    u16 unk84;
    u16 unk86;
    char pad88[0x14];
    u16 unk9C;
    s16 unk9E;
    char padA0[2];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    char padA8[0xE];
    s16 unkB6;
    char padB8[0x14];
    s16 unkCC;
    char padCE[0x22];
    u8 unkF0;
    char padF1[0x1B];
    s32 unk10C;
    char pad110[0x178];
    Vec3 unk288;
    char pad294[0x64];
    u8 unk2F8;
    char pad2F9[0x5B];
    SLOT_OF(Wall) unk354;
} Man;                                  /* 0x358 */
typedef struct {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

void func_80017780(s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EB77C(Man *, s32, Man *, s32);
void func_800EC880(Man *, s32);
void func_800EC8EC(Man *, Man *);
s16 func_800EE4D4(Wall *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(Man *, Man *, Man *);
#endif
void func_8012C974(Man *, Man *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 and func_8012EAC4 */
void func_8012C9B0(Man *, Man *, s32, f32, s32, s32);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Man *, s32);
#endif

void func_8011AC94(Task *arg0) {
    u16 flags;
    s32 frame;
    s32 end;

    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 2);
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x1C) {
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 4;
        } else if (SLOT_PTR(Man, arg0->unk30)->unk78 & 0x2000000) {
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 6;
        } else {
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 1:
        if (!(SLOT_PTR(Man, arg0->unk30)->unk78 & 0x100)) {
            func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            if (SLOT_PTR(Man, arg0->unk2C)->unkF0 & 4) {
                func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x2ED1, 0);
                func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0xB, SLOT_PTR(Man, arg0->unk30), 0xC);
                SLOT_PTR(Man, arg0->unk2C)->unk18 = 3;
                SLOT_PTR(Man, arg0->unk30)->unk18 = 3;
                SLOT_PTR(Man, arg0->unk2C)->unk78 = SLOT_PTR(Man, arg0->unk30)->unk78 & 0x100;
                SLOT_PTR(Man, arg0->unk30)->unk86 = SLOT_PTR(Man, arg0->unk2C)->unk86;
                SLOT_PTR(Man, arg0->unk30)->unkCC = SLOT_PTR(Man, arg0->unk2C)->unkCC;
            } else {
                func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 0);
                SLOT_PTR(Man, arg0->unk2C)->unk18++;
            }
        }
        break;
    case 2:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA6 == 0x2ED4) {
            func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 4.0f, 0xFFFFE);
            func_8012F660(arg0, 0x252);
        } else {
            if (!(SLOT_PTR(Man, arg0->unk30)->unk78 & 0x100)) {
                func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
            }
            if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
#ifdef TARGET_PC
                /* PC: the N64's statement; unk2C holds the handle of the record. */
                Man *man = SLOT_PTR(Man, arg0->unk2C);
                func_8012EAC4(man->unk10C, func_80131C40((void *)man, 8), &man->unk288.x);
#else
                func_8012EAC4(arg0->unk2C->unk10C, func_80131C40(arg0->unk2C, 8), &arg0->unk2C->unk288);
#endif
                func_800EB6D4(SLOT_PTR(Man, arg0->unk2C), 3);
                SLOT_PTR(Man, arg0->unk2C)->unk18 = 2;
                SLOT_PTR(Man, arg0->unk2C)->unkB6 = 0;
            }
        }
        break;
    case 3:
        if (!(SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x100)) {
            func_8012C974(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 2);
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 <= 0) {
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30)->unkA6 + 1, 0);
            SLOT_PTR(Man, arg0->unk2C)->unk18--;
        }
        break;
    case 4:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA4 == SLOT_PTR(Man, arg0->unk2C)->unk2F8 && (SLOT_PTR(Man, arg0->unk2C)->unkF0 & 4)) {
            func_800EC880(SLOT_PTR(Man, arg0->unk2C), 4);
            func_800EC8EC(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C));
            func_8011CF9C(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), SLOT_PTR(void, arg0->unk2C));
            flags = SLOT_PTR(Man, arg0->unk2C)->unk9C;
            func_800EB77C(SLOT_PTR(Man, arg0->unk2C), 0xB, SLOT_PTR(Man, arg0->unk30), 0xC);
            SLOT_PTR(Man, arg0->unk2C)->unk18 = 6;
            SLOT_PTR(Man, arg0->unk30)->unk18 = 5;
            SLOT_PTR(Man, arg0->unk2C)->unk78 = SLOT_PTR(Man, arg0->unk30)->unk78;
            SLOT_PTR(Man, arg0->unk30)->unk9C = flags;
            if (SLOT_PTR(Man, arg0->unk30)->unk9C & 0x18) {
                SLOT_PTR(Man, arg0->unk30)->unk354 = SLOT_PTR(Man, arg0->unk2C)->unk354;
            }
            SLOT_PTR(Man, arg0->unk30)->unk84 |= 1;
            if (SLOT_PTR(Man, arg0->unk30)->unk9C & 0x10) {
                func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x321A, 0);
                func_8012F848(SLOT_PTR(Man, arg0->unk30), 0x3219, 0);
            } else {
                func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x2EE1, 3);
                func_8012F848(SLOT_PTR(Man, arg0->unk30), 0x2EE2, 3);
            }
            break;
        }
    case 5:
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x18) {
            func_8012C9B0(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0, 4.0f, 0, 0xFFFFE);
        }
        if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 0x10) {
            end = (SLOT_PTR(Man, arg0->unk2C)->unk84 & 1) ? 0xA62 : 0xA61;
        } else {
            frame = (SLOT_PTR(Man, arg0->unk2C)->unk84 & 1) ? 0x6D : 0x1D;
            if (SLOT_PTR(Man, arg0->unk2C)->unkA4 == frame) {
                if (SLOT_PTR(Man, arg0->unk2C)->unk9C & 4) {
                    func_80017780(SLOT_PTR(Man, arg0->unk2C)->unk9E, 7);
                } else {
                    func_80017780(SLOT_PTR(Man, arg0->unk2C)->unk9E, func_800EE4D4(SLOT_PTR(Wall, SLOT_PTR(Man, arg0->unk2C)->unk354)));
                }
            }
            end = (SLOT_PTR(Man, arg0->unk30)->unk78 & 4) ? 0xA55 : 0xA56;
        }
        func_8012F660(arg0, end);
        break;
    case 6:
        func_8012C9B0(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), 0, 1.0f, 0, 2);
        func_8012F660(arg0, 0x49);
        break;
    }
}
