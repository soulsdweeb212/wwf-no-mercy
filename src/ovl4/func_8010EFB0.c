#include "common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct O {
    char pad0[8];
    s32 unk8;
    char padC[8];
    s32 unk14;
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    s32 unk28;
    char pad2C[0x54];
    u16 unk80;
    u16 unk82;
    char pad84[2];
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    char pad8C[2];
    u16 unk8E;
    char pad90[0xE];
    s16 unk9E;
    char padA0[2];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    char padA8[0x14];
    s16 unkBC;
    char padBE[0xE];
    s16 unkCC;
    char padCE[0x21];
    u8 unkEF;
    u8 unkF0;
    char padF1[0x1B];
    s32 unk10C;
    char pad110[0x10];
    u8 unk120[0x168];
    u8 unk288[0x10];
    s32 unk298;
    char pad29C[0x1C];
    f32 unk2B8;
    char pad2BC[0x34];
    u8 unk2F0;
    u8 unk2F1;
    char pad2F2[4];
    u8 unk2F6;
} O;
typedef struct A {
    s32 unk0;
    char pad4[0x1C];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(O) unk2C;
    SLOT_OF(O) unk30;
} A;
extern s32 D_801590D0[];
extern V3 D_8014D1A8[];
extern const f64 D_80150838;
s32 func_8010FF78(A *, s32 *);
s32 func_80110D7C(A *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80110A90 */
s32 func_80110A90(A *, s32);
#endif
s32 func_80110410(A *);
s32 func_801109D8(A *);
void func_80137FD0(O *);
s32 func_80137E74(O *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(O *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012F848 */
void func_800EB6D4(O *, s32);
void func_8012F848(O *, s32, s32);
#endif
void func_8012F660(A *, s32);
s32 func_80130364(A *, s32, s32);
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C, func_8012EA9C and func_8012EAC4 */
s32 func_8012E13C(s32, s32);
s32 func_8012EA9C(void *, void *);
void func_8012EAC4(s32, f32, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(O *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C, func_8012C928 and func_80131BD0 */
void func_80131BD0(O *, void *);
void func_8012C00C(O *, f32);
void func_8012C928(O *, f32, s32, s32);
#endif
void func_80144260(O *);
void func_80141880(O *, s32);

void func_8010EFB0(A *a) {
    O *o;
    s32 s1;
    s32 r;

    o = SLOT_PTR(O, a->unk2C);
    o->unk80 |= 0x20;
    func_80137FD0(o);
    switch (o->unk18) {
    case 0:
        if (func_8010FF78(a, &D_801590D0[a->unk0]) == 0) {
            if (o->unk82 & 2) {
                if (o->unkA6 != 0x2E12) {
                    if (o->unkA6 != 0x2DE1) {
                        func_8012F848(o, 0x2DE1, 2);
                    }
                }
            }
            func_800EB5E0(o, 1);
            o->unk80 &= 0xFFFE;
            o->unk8A |= 0x100;
            return;
        }
        o->unkBC = -1;
        if (o->unk86 & 0x1000) {
            func_800EB6D4(o, 4);
            o->unk18 = 5;
            return;
        }
        o->unk28 = D_801590D0[a->unk0];
        s1 = (o->unk82 & 2) ? 2 : 3;
        func_8012F848(o, func_80130364(a, 4, 0), s1);
        o->unk298 = func_8012E294(D_801590D0[a->unk0], o->unk10C) / o->unkA2;
        o->unk18++;
    case 1:
        o->unk86 |= 0x2000;
        if (o->unkA2 <= 0) {
            o->unk10C = D_801590D0[a->unk0];
            if (o->unk82 & 2) {
                func_8012F848(o, func_80130364(a, 5, 0), 0);
                func_80131BD0(o, o->unk288);
                func_8012C928(o, 1.0f, 0, 2);
            } else {
                o->unk88 |= 1;
            }
            o->unk18++;
            return;
        }
        if (o->unk82 & 0x3C5) {
            o->unk10C = func_8012E13C(o->unk10C, o->unk298);
        }
        if (func_80110D7C(a, 0)) return;
        if (func_80110A90(a, D_801590D0[a->unk0])) {
            o->unk298 = D_801590D0[a->unk0];
        }
        return;
    case 2:
        if (func_80137E74(o)) {
            o->unk18++;
            return;
        }
        if (o->unk82 & 2) {
            func_8012F848(o, func_80130364(a, 5, 0), 0);
        } else {
            func_8012F848(o, func_80130364(a, 5, 0), 1);
        }
        if (o->unk86 & 8) {
            o->unk10C = func_8012EA9C(o->unk120, &D_8014D1A8[o->unkCC]);
            func_8012EAC4(o->unk10C, func_80131C40(o, 8), o->unk288);
        }
        if (func_80110D7C(a, 1)) return;
        if (!(o->unk8E & 1) || o->unkA4 == 1) {
            func_80144260(o);
            o->unk8E |= 1;
        }
        if (func_80110A90(a, o->unk10C)) {
            o->unk298 = o->unk10C;
            return;
        }
        if (func_80110410(a) && o->unk14 != 8) {
            if ((o->unk14 != 0x62 && o->unk14 != 0x2A) || !(o->unkEF & 1)) {
                func_80141880(o, 0);
            }
        }
        if (!(o->unkF0 & 2)) return;
        o->unk18++;
        return;
    case 3:
        r = func_80130364(a, 6, 0);
        if (o->unk82 & 2) {
            s1 = 0;
        } else {
            s1 = 1;
        }
        func_8012F848(o, r, s1);
        func_8012C00C(o, 4.0f);
        func_8012C928(o, 1.0f, 0, 2);
        if (func_801109D8(a)) return;
        func_8012F660(a, 0);
        return;
    case 4:
        func_8012F848(o, 0x2E4A, 3);
        o->unk18++;
    case 5:
        func_80131BD0(o, o->unk288);
        func_8012C00C(o, 4.0f);
        func_8012C928(o, 1.0f, 0, 0x22);
        if (o->unkA4 >= o->unk2F6 && (o->unk82 & SLOT_PTR(O, a->unk30)->unk82 & 5) && SLOT_PTR(O, a->unk30)->unk8 == o->unk9E) {
            switch (SLOT_PTR(O, a->unk30)->unk14) {
            case 34:
                if (SLOT_PTR(O, a->unk30)->unk18 < 2) break;
            case 7: case 8: case 35: case 36: case 37: case 38: case 39:
                if (SLOT_PTR(O, a->unk30)->unkA4 >= SLOT_PTR(O, a->unk30)->unk2F0 &&
                    SLOT_PTR(O, a->unk30)->unk2F1 >= SLOT_PTR(O, a->unk30)->unkA4 && o->unk2B8 < D_80150838 &&
                    func_8012E0DC(func_8012E294(o->unk10C, SLOT_PTR(O, a->unk30)->unk10C)) >= 0x2AB &&
                    (u32)(func_8012E294(o->unk10C, o->unk24) + 0x5FF) < 0x51C) {
                    SLOT_PTR(O, a->unk30)->unk8E |= 0x40;
                }
                break;
            }
        }
        if (o->unkA4 == 0xB && !(a->unk20 & 0x20)) {
            func_8012F848(o, 0x2E4B, 1);
            o->unk18++;
        }
        if (o->unkA2 <= 0) {
            o->unk18 = 2;
        }
        return;
    case 6:
        func_8012C00C(o, 4.0f);
        func_8012C928(o, 1.0f, 0, 0x22);
        func_8012F660(a, 0);
        return;
    }
}
