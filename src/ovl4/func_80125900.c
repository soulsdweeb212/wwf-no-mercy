#include "common.h"

typedef struct E {
    char pad0[0x18];
    s32 f18;
    char pad1C[0x24 - 0x1C];
    s32 f24;
    char pad28[0x78 - 0x28];
    s32 f78;
    char pad7C[0x82 - 0x7C];
    u16 f82;
    char pad84[0x8A - 0x84];
    u16 f8A;
    char pad8C[0xA2 - 0x8C];
    s16 fA2;
    s16 fA4;
    s16 fA6;
    char padA8[0xD0 - 0xA8];
    u16 fD0;
    char padD2[0xEC - 0xD2];
    u8 fEC;
    u8 fED;
    u8 fEE;
    char padEF[0xFC - 0xEF];
    u8 fFC[0x2F1 - 0xFC];
    u8 f2F1;
} E;
typedef struct A {
    s32 f0;
    char pad4[0x20 - 4];
    u16 f20;
    char pad22[0x2C - 0x22];
    E *e;
    E *p;
} A;
typedef struct E358 {
    char pad[0x358];
} E358;
extern E358 D_80159990[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(E *, s32);
#endif
void func_800EB948(E *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 */
void func_800EBA84(E *, s32, s32, s32);
#endif
void func_800EBBF4(E *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(E *, s32, s32);
#endif
void func_80125D44(A *);
s32 func_801260A4(A *);
s32 func_80126384(E *);
s32 func_801269DC(E *, E358 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C, func_8012C928 and func_8012E2D8 */
void func_8012C00C(E *, f32);
void func_8012C928(E *, f32, s32, s32);
s32 func_8012E2D8(E *, E *);
#endif
void func_8012F660(A *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80130878 */
void func_8012F848(E *, s32, s32);
s32 func_80130878(E *, s32);
#endif
void func_80131E08(A *, s32, s32);
void func_80132AC0(s32);
void func_80132AE8(s32, u8 *);
void func_80141880(E *, s32);

void func_80125900(A *a) {
    s32 r;
    s32 idx;
    s32 anim;
    f32 f;
    E *e;

    switch (a->e->f18) {
    case 0:
        func_80132AC0(a->f0);
        a->e->f18 += 1;
    case 1:
        a->e->f78 = 0;
        if (a->e->fEE & 4) {
            a->e->f78 |= 1;
        }
        a->e->fD0 = 0;
        a->e->f18 += 1;
    case 2:
        a->e->fD0 += 1;
        if (a->e->f8A & 0x80) {
            if (a->e->f82 & 2) {
                a->e->f8A |= 0x800;
            }
            f = 4.0f;
            func_8012C00C(a->e, f);
            func_8012C928(a->e, f, 0, 0xFFFFE);
            if (a->e->fA2 <= 0) {
                a->e->f8A &= 0xFF7F;
                e = a->e;
                if (e->f8A & 0x800) {
                    func_800EBBF4(e, e->fFC);
                    func_8012F848(a->e, 0x2E12, 2);
                    return;
                }
            }
        }
        if (!(a->e->f8A & 0x80)) {
            func_80131E08(a, a->f20, 2);
            if (!(a->e->f82 & 2)) {
                func_800EBA84(a->e, a->e->f24, 0x155, 0x200);
            }
        }
        func_80132AE8(a->f0, &a->e->fED);
        if (func_801260A4(a)) {
            return;
        }
        e = a->e;
        if (!(e->fED & 3)) {
            return;
        }
        if (e->fED & 8) {
            func_800EB6D4(e, 0x22);
            a->e->f18 = 1;
            return;
        }
        if (e->fED & 1) {
            e->f78 |= 4;
        }
        func_800EB948(a->e, 3);
        return;
    case 3:
        func_80141880(a->e, 0);
        func_80125D44(a);
        a->e->f18 += 1;
        return;
    case 4:
        if (!(a->e->f78 & 0x68) && !(a->e->fA4 > a->e->f2F1)) {
            func_800EBA84(a->e, a->e->f24, 0x22, 0);
        }
        idx = func_80126384(a->e);
        if (idx != -1 && func_801269DC(a->e, &D_80159990[idx])) {
            return;
        }
        if (!(a->e->f82 & 2)) {
            func_8012C00C(a->e, 2.0f);
            if (a->e->fA6 != 0x2E7D) {
                func_8012C928(a->e, 1.0f, 0, 2);
            }
        }
        if ((a->e->f78 & 0x40) && a->e->fA4 > a->e->f2F1) {
            a->e->f18 += 1;
        }
        func_8012F660(a, 0);
        return;
    case 5:
        func_8012C00C(a->e, 2.0f);
        func_8012C928(a->e, 1.0f, 0, 2);
        func_8012F660(a, 0);
        return;
    case 7:
        a->e->f78 = 0x810;
        if (a->e->fEE & 4) {
            a->e->f78 |= 5;
        }
        func_8012F848(a->e, 0x2E76, 3);
        a->e->f18 = 4;
        return;
    case 8:
        r = func_8012E2D8(a->e, a->p);
        func_800EC698(a->e, a->f0, (r & 8) ? 0x69 : 0x68);
        if ((a->e->f82 & a->p->f82 & 0x3C5) && !(a->p->fEC & 0x19)) {
            anim = func_80130878(a->e, 0);
        } else {
            anim = 0x2E80;
        }
        func_8012F848(a->e, anim, 3);
        a->e->f78 = 0x840;
        a->e->f18 = 4;
        return;
    }
}
