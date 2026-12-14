#include "common.h"

typedef struct W13 {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x66];
    u16 unk82;
    char pad84[6];
    u16 unk8A;
    char pad8C[0xE];
    u16 unk9A;
    char pad9C[6];
    s16 unkA2;
    s16 unkA4;
    char padA6[0x34];
    u16 unkDA;
    char padDC[0xE];
    u8 unkEA;
    char padEB[0x203];
    u8 unk2EE;
    char pad2EF;
    u8 unk2F0;
    u8 unk2F1;
    char pad2F2[0x16];
    s16 unk308;
    char pad30A[0x46];
    SLOT_OF(void) unk350;
} W13;
typedef struct A13 {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(W13) unk2C;
    s32 unk30;
} A13;
extern s32 D_80146C30[];
extern s32 D_80146C28[];
extern u32 D_8014DB60[];
extern u32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EC698 */
void func_800EB6D4(W13 *, s32);
void func_800EC698(W13 *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(W13 *, s32, s32);
#endif
void func_801211F8(W13 *, s32);
void func_8012C070(W13 *, s32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
void func_8012C928(W13 *, f32, s32, s32);
#endif
void func_8012F660(A13 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_8012F848(W13 *, s32, s32);
void func_8012FFF0(W13 *);
s32 func_80130878(W13 *, s32);
void func_80139E74(W13 *);
s32 func_80139F10(W13 *, s32);
#endif
void func_8013A63C(W13 *, s32);

void func_8013BB78(A13 *arg0) {
    W13 *s = SLOT_PTR(W13, arg0->unk2C);

    switch (s->unk18) {
    case 0:
        s->unkEA = 0;
        func_800EC698(s, arg0->unk0, s->unk308);
        func_8012F848(s, func_80130878(s, 0), 1);
        if (s->unkDA & 1) {
            s->unk9A = 0xC00;
            s->unk350 = PTR_SLOT(D_80146C30);
        } else {
            s->unk9A = 0x300;
            s->unk350 = PTR_SLOT(D_80146C28);
        }
        if (s->unk308 == 0x10B) {
            s->unk18 = 4;
            break;
        }
        s->unk18++;
        break;
    case 1:
        if (s->unkA2 > 0) {
            break;
        }
        func_8012F848(s, func_80130878(s, 1), 1);
        s->unk18++;
        break;
    case 2:
        if (s->unkA4 >= s->unk2F0) {
            s->unk82 = (s->unk82 & 0xFFFE) | 4;
        }
        if (func_80139F10(s, SLOT_PTR(void, arg0->unk30))) {
            if (s->unkEA & 8) {
                func_800EC990(s, SLOT_PTR(void, arg0->unk30), 0);
            }
            s->unk18++;
        }
        if (s->unk2EE != 2) {
            s->unk82 = (s->unk82 & 0xFFFB) | 1;
        }
    case 3:
        s->unk8A |= 0x40;
        if (!(s->unkEA & 8)) {
            D_80162A7C &= ~D_8014DB60[arg0->unk0];
        }
        func_801211F8(s, 0x400);
        if (s->unkA4 >= s->unk2F1) {
            s->unk8A &= 0xFFBF;
            if (s->unk2EE == 2) {
                func_8013A63C(s, 0);
                func_8012C928(s, 4.0f, 0, 0xFFFFE);
            } else {
                func_8012C070(s, s->unk9A, 4.0f);
                func_8012C928(s, 4.0f, 0, 0xFFFFE);
            }
        }
        if (s->unkA2 <= 0) {
            func_8012FFF0(s);
            if (s->unkEA & 8) {
                func_800EB6D4(s, 0x30);
            } else {
                func_80139E74(s);
            }
        }
        break;
    case 4:
        if (s->unk2EE != 2) {
            func_8012C070(s, s->unk9A, 4.0f);
            func_8012C928(s, 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(arg0, 0x2000);
        break;
    }
}
