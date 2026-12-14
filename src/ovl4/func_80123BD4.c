#include "common.h"

typedef struct E {
    char pad0[0x14];
    s32 f14;
    s32 f18;
    char pad1C[0x3C - 0x1C];
    s32 f3C;
    char pad40[0x84 - 0x40];
    u16 f84;
    char pad86[0x8A - 0x86];
    u16 f8A;
    char pad8C[0x9E - 0x8C];
    s16 f9E;
    char padA0[0xA4 - 0xA0];
    s16 fA4;
    char padA6[0xE3 - 0xA6];
    u8 fE3;
    char padE4[0xEF - 0xE4];
    u8 fEF;
    char padF0[0x2EC - 0xF0];
    u8 f2EC;
    char pad2ED[0x2F1 - 0x2ED];
    u8 f2F1;
} E;
typedef struct P {
    char pad0[0x80];
    u16 f80;
    char pad82[0x8A - 0x82];
    u16 f8A;
    char pad8C[0xB4 - 0x8C];
    u16 fB4;
} P;
typedef struct A {
    s32 f0;
    char pad4[0x2C - 4];
    SLOT_OF(E) e;
    SLOT_OF(P) p;
} A;
typedef struct E358 {
    s32 f0;
    s32 f4;
    s32 f8;
    char padC[0x80 - 0xC];
    u16 f80;
    char pad82[0x358 - 0x82];
} E358;
extern s16 D_801469B0[];
extern s32 D_8014DB60[];
extern E358 D_80159990[];
extern s32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4, func_800EC698 and func_80130878 */
s32 func_80130878(E *, s32);
void func_800EB6D4(void *, s32);
void func_800EC698(E *, s32, s32);
#endif
void func_800EC880(E *, s32);
void func_800EC8EC(E *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(E *, P *, s32);
#endif
s32 func_8012069C(E *, s32, s32);
void func_80122480(E *, void *);
void func_80122B18(E *);
s32 func_8012BF50(E *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
void func_8012C00C(E *, f32);
#endif
void func_8012F660(A *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848, func_80142E24 and func_801445F8 */
void func_8012F848(E *, s32, s32);
s32 func_80142E24(void);
void func_801445F8(s16, s32, s32);
#endif

void func_80123BD4(A *a) {
    s16 *v1;
    s32 s0;
    s32 s2;
    E358 *s3;
    s32 d;

    switch (SLOT_PTR(E, a->e)->f18) {
    case 0:
        if (SLOT_PTR(E, a->e)->f14 == 0x62 && (SLOT_PTR(E, a->e)->fEF & 1)) {
#ifdef TARGET_PC
            /* PC: the N64 call passes no argument: a->e is still in a0, where the callee reads it. The PC passes it. */
            func_8012F848(SLOT_PTR(void, a->e), func_80142E24((u8 *)SLOT_PTR(E, a->e)) * 5 + 0x30CE, 3);
#else
            func_8012F848(a->e, func_80142E24() * 5 + 0x30CE, 3);
#endif
            func_800EC880(SLOT_PTR(E, a->e), 0x68);
        } else {
            E *e = SLOT_PTR(E, a->e);
            s32 sel = e->f14;
            if (sel == 0x28) {
#ifdef TARGET_PC
                /* PC: a->e is still in a0 here too. */
                func_8012F848(SLOT_PTR(void, a->e), func_80142E24((u8 *)SLOT_PTR(E, a->e)) * 5 + 0x30CD, 3);
#else
                func_8012F848(a->e, func_80142E24() * 5 + 0x30CD, 3);
#endif
                func_800EC880(SLOT_PTR(E, a->e), 0x6E);
            } else {
                v1 = D_801469B0;
                if (sel == 0x62) {
                    v1 += 4;
                }
                if (SLOT_PTR(P, a->p)->f80 & 0x10) {
                    e->f84 |= 1;
                    v1 += 2;
                }
                if (SLOT_PTR(P, a->p)->f8A & 1) {
                    v1 += 1;
                }
                func_800EC698(SLOT_PTR(void, a->e), a->f0, *v1);
                func_8012F848(SLOT_PTR(void, a->e), func_80130878(SLOT_PTR(void, a->e), 0), 3);
            }
        }
        SLOT_PTR(P, a->p)->fB4 += SLOT_PTR(E, a->e)->f2F1;
        SLOT_PTR(E, a->e)->f18 += 1;
        return;
    case 1:
        D_80162A7C &= ~D_8014DB60[a->f0];
        s0 = func_8012069C(SLOT_PTR(E, a->e), 0, (SLOT_PTR(E, a->e)->f14 == 0x28) ? 4 : 2);
        if (s0 != -1) {
            s3 = &D_80159990[s0];
            func_800EC8EC(SLOT_PTR(E, a->e), s3);
            if (SLOT_PTR(E, a->e)->f14 == 0x28) {
                func_801445F8(SLOT_PTR(E, a->e)->f9E, SLOT_PTR(E, a->e)->f3C, 0);
                s2 = 2;
                func_80122480(SLOT_PTR(E, a->e), s3);
            } else {
                s2 = 0;
            }
            func_800EC990(SLOT_PTR(void, a->e), SLOT_PTR(void, a->p), s2);
            D_80159990[s0].f0 = a->f0;
            D_80159990[s0].f8 = a->f0;
            func_800EB6D4(&D_80159990[s0], 0x63);
            d = SLOT_PTR(E, a->e)->f2EC - SLOT_PTR(E, a->e)->fA4;
            if (d < 0x1E) {
                d = 0x1E - d;
            } else {
                d = 0;
            }
            SLOT_PTR(P, a->p)->fB4 -= d;
            SLOT_PTR(E, a->e)->fE3 = 0;
            SLOT_PTR(E, a->e)->f18 += 1;
        }
    case 2:
        s0 = func_8012BF50(SLOT_PTR(E, a->e), 0, -1);
        if (s0 != -1) {
            if (s0 < 4 && (D_80159990[s0].f80 & 8)) {
                if (SLOT_PTR(E, a->e)->fA4 < SLOT_PTR(E, a->e)->f2F1) {
                    if (SLOT_PTR(E, a->e)->f84 & 1) {
                        func_8012C00C(SLOT_PTR(void, a->e), 4.0f);
                    }
                } else {
                    func_8012C00C(SLOT_PTR(void, a->e), 8.0f);
                }
            } else {
                SLOT_PTR(E, a->e)->f8A |= 0x6000;
                func_8012C00C(SLOT_PTR(void, a->e), 4.0f);
            }
        } else {
            if (SLOT_PTR(E, a->e)->fA4 > SLOT_PTR(E, a->e)->f2F1) {
                func_8012C00C(SLOT_PTR(void, a->e), 8.0f);
            }
        }
        SLOT_PTR(E, a->e)->f8A |= 0x6000;
        func_80122B18(SLOT_PTR(E, a->e));
        func_8012F660(a, 0);
        return;
    }
}
