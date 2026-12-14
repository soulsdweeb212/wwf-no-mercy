#include "common.h"

#ifdef TARGET_PC
/* PC: SLOT_OF and SLOT_PTR need a name for the type that the field points to. */
typedef struct { char p[0x20]; s32 f; } P310;
#endif
typedef struct Inner {
    char pad0[0x18];
    s32 state;
    char pad1c[0x7C - 0x1C];
    s32 flags;
    char pad80[0x310 - 0x80];
#ifdef TARGET_PC
    SLOT_OF(P310) p310;
#else
    struct { char p[0x20]; s32 f; } *p310;
#endif
} Inner;
typedef struct Outer {
    s32 u0;
    s32 u4;
    char pad8[0x2C - 8];
    SLOT_OF(Inner) p2C;
    s32 u30;
} Outer;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
s32 func_80130878(Inner *, s32);
#endif
void func_800EBBB4(Inner *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Inner *, s32, s32);
#endif
s32 func_8012253C(Inner *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
void func_8012C00C(Inner *, f32);
#endif
void func_8012C244(Outer *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012CA7C */
void func_8012C928(Inner *, f32, s32, s32);
void func_8012CA7C(Inner *, s32, s32, s32);
#endif
s32 func_8012DFF4(Inner *);
void func_8012F660(Outer *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Inner *, s32, s32);
#endif

void func_800E9A54(Outer *arg0, s32 arg1, s32 a2) {
    s32 s1;
    f32 f;
    Inner *p = SLOT_PTR(Inner, arg0->p2C);

    switch (p->state) {
    case 0:
        if (p->flags & 0x3FE) {
            s1 = arg0->u4;
            if (p->flags & 2) a2 = 0xBB;
            if (p->flags & 4) a2 = 0xBD;
            if (p->flags & 8) a2 = 0xBF;
            if (p->flags & 0x10) a2 = 0xC1;
            if (p->flags & 0x20) a2 = 0xC3;
            if (p->flags & 0x40) a2 = 0xC5;
            if (p->flags & 0x80) a2 = 0xC7;
            if (p->flags & 0x100) a2 = 0xC9;
            if (SLOT_PTR(Inner, arg0->p2C)->flags & 0x200) a2 = 0xCB;
        } else {
            s1 = arg0->u0;
            if (p->flags & 1) {
                a2 = (func_8012DFF4(p) % 2) + 0xB7;
            } else {
                a2 = (-(func_8012253C(p) != 0) & 0xB5) | 0xB4;
            }
        }
        func_800EC698(SLOT_PTR(Inner, arg0->p2C), s1, a2);
        func_800EBBB4(SLOT_PTR(Inner, arg0->p2C));
        func_8012F848(SLOT_PTR(Inner, arg0->p2C), func_80130878(SLOT_PTR(void, arg0->p2C), 0), 2);
        SLOT_PTR(Inner, arg0->p2C)->state = SLOT_PTR(Inner, arg0->p2C)->state + 1;
        break;
    case 1:
        if (SLOT_PTR(P310, p->p310)->f & 0x01000000) {
            f = 4.0f;
            func_8012C00C(p, f);
            func_8012C928(SLOT_PTR(Inner, arg0->p2C), f, 0, 0xFFFFE);
        } else {
            func_8012C244(arg0, 0x65, 3, 2);
            func_8012CA7C(SLOT_PTR(Inner, arg0->p2C), SLOT_PTR(void, arg0->u30), 0, 0);
        }
        func_8012F660(arg0, 0x2480);
        break;
    }
}
