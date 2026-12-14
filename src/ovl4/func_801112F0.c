#include "common.h"

typedef struct W {
    s32 unk0;
    char pad4[0xC];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char pad1C[0x28];
    s32 unk44;
    char pad48[0x20];
    s32 unk68;
    char pad6C[4];
    s32 unk70;
    s32 unk74;
    char pad78[8];
    union { s32 w; struct { u16 h0; u16 h2; } h; } unk80;
    u16 unk84;
    u16 unk86;
    char pad88[2];
    u16 unk8A;
    char pad8C[0x12];
    s16 unk9E;
    char padA0[0x4C];
    u8 unkEC;
    char padED[3];
    u8 unkF0;
    char padF1[0x2F];
    u8 unk120[0x168];
    s32 unk288;
    char pad28C[4];
    s32 unk290;
    char pad294[0xC4];
} W;
typedef struct B4 { s32 unk0; char pad4[0x3C]; u8 unk40[0x74]; } B4;
extern W D_80159990[];
#ifdef TARGET_PC
/* PC: D_8016AE14 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE14 ((B4 *)(D_8016AE10 + 0x4))
#else
extern B4 D_8016AE14[];
#endif
void func_80141880(W *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(W *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EB704 */
void func_800EB6D4(W *, s32);
void func_800EB704(W *, s32);
#endif
void func_800EB730(W *, s32);
void func_800EC880(W *, s32);
void func_800EC8EC(W *, W *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801117E4 */
s32 func_801117E4(W *, W *, u16);
#endif
s32 func_8012BF50(W *, s32, s32);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E2D8, func_8012EA9C and func_8012EAC4 */
s32 func_8012E2D8(W *, W *);
void *func_8012EA9C(void *, void *);
void func_8012EAC4(void *, f32, void *);
#endif
void func_80141D70(s32, s32, void *);

s32 func_801112F0(W *a, s32 b, u16 c) {
    s32 t, idx, s0, v;
    W *s1;
    s32 k;
    u8 sp[16];

    v = func_8012BF50(a, 0, -1);
    idx = v;
    a->unk68 = v;
    if (v != -1) {
        if (v < 0x64) {
            a->unk8A &= ~2;
            s1 = &D_80159990[v];
            s1->unk8A &= ~2;
            t = func_8012E2D8(a, s1);
            if (t & 2) a->unk8A |= 2;
            if (t & 8) s1->unk8A |= 2;
            if (s1->unk80.h.h0 & 0x20) {
                if (a->unk80.h.h2 & 2) {
                    func_800EB704(a, 0x2D);
                    func_800EB704(s1, 0x2D);
                    a->unk70 = 0;
                    a->unk74 = 0x80400;
                    a->unk0 = s1->unk9E;
                    s1->unk70 = 0;
                    s1->unk74 = 0x80400;
                    s1->unk0 = a->unk9E;
                    return 1;
                }
                func_80141880(a, 0);
                func_80141880(s1, 0);
                func_800EB5E0(a, 5);
                func_800EB5E0(s1, 5);
                return 1;
            }
            if ((u32)(s1->unk14 - 0x4C) < 2 && !(s1->unk8A & 2)) {
                func_80141880(a, 0);
                func_800EB5E0(a, 5);
                func_800EB5E0(s1, 0x4D);
                s1->unk18 = 2;
                return 1;
            }
            if (a->unk86 & 0x20) {
                if (s1->unk14 == 0x18) {
                    func_800EB5E0(a, 5);
                    func_800EB704(s1, 0x2D);
                    s1->unk70 = 0;
                    s1->unk74 = 4;
                    return 1;
                }
                if (s1->unkEC & 0x10) {
                    func_800EB5E0(a, 5);
                    func_800EB6D4(s1, 0x70);
                    s1->unk84 |= 1;
                    return 1;
                }
                if (s1->unk80.h.h2 & 8) {
                    func_800EC880(a, 0x5C);
                    func_800EC8EC(a, a);
                    a->unk70 = 0;
                    a->unk74 = 0x8000000;
                    func_800EB6D4(a, func_8012E040(0x64) ? 0x2D : 0x35);
                    func_800EB730(s1, 0xB2);
                    t = s1->unk84;
                    s1->unk84 = t | 5;
                    if (a->unk86 & 0x40) s1->unk84 = t | 7;
                    return 1;
                }
            }
            t = func_801117E4(a, s1, c);
            if (t != 0) {
                if (t == 1) {
                    func_80141880(a, 0);
                    func_800EB6D4(a, 0x9F);
                    return 1;
                }
                return 0;
            }
            if ((a->unk86 & 0x80) && idx == a->unk0 && D_80159990[idx].unk14 == 0x1D) return 0;
            if (s1->unk14 == 0x1D && (s1->unk84 & 1)) return 0;
            if (a->unk80.h.h2 & 2) {
#ifdef TARGET_PC
                /* PC: the N64 reads the two 16-bit fields at +0x80 and +0x82 as one number. 0x10000 is bit 0 of its
                 * high half, h0, and 0x800 lies in its low half, h2. */
                if (!(s1->unk80.h.h0 & 1) && !(s1->unk80.h.h2 & 0x800)) {
#else
                if (!(s1->unk80.w & 0x10800)) {
#endif
                    func_800EB704(a, 0x2D);
                    a->unk70 = 0;
                    a->unk74 = 0x80200;
                    func_800EB704(s1, 0x2D);
                    s1->unk70 = 0;
                    s1->unk74 = 0x80400;
                    s1->unk0 = a->unk9E;
                    return 1;
                }
                if (b == 0) {
                    a->unk288 = 0;
                    a->unk290 = 0;
                    a->unkF0 |= 2;
                    return 0;
                }
            }
        } else {
            k = a->unk44 - 0x64;
            if (a->unk86 & 0x20) {
                if (D_8016AE14[k].unk0 == 0x19) {
                    func_800EC880(a, 0x5C);
                    func_800EC8EC(a, a);
                    a->unk70 = 0;
                    a->unk74 = 0x8000000;
                    func_800EB6D4(a, func_8012E040(0x64) ? 0x2D : 0x35);
                    s0 = (a->unk86 & 0x40) ? 0xB : 0xA;
                    func_8012EAC4(func_8012EA9C(a->unk120, D_8016AE14[k].unk40), 1.0f, sp);
                    func_80141D70(k, s0, sp);
                    return 1;
                }
            } else {
                func_80141D70(k, 0, 0);
            }
        }
        func_800EB6D4(a, 3);
        a->unk18 = 3;
        return 1;
    }
    a->unk10 = v;
    return 0;
}
