#include "common.h"

typedef struct { s16 p0; s16 p2; s16 h4; } E;
typedef struct { char p0[0x18]; s32 st; char p1c[0x5C]; u32 f78; char p7c[0x28C]; s16 h308; char p30a[6]; SLOT_OF(E) e; } B;
typedef struct { char p0[0x2C]; SLOT_OF(B) b; s32 x30; } T;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C, func_8012F848 and func_80130878 */
extern void func_8012CA7C();
extern s32 func_80130878();
extern void func_8012F848();
#endif
#ifndef TARGET_PC
extern void func_800EBBB4();
#else
extern void func_800EBBB4(u8 *); /* PC: the one parameter that its definition has; the N64 call passes two */
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
extern void func_800EE1E4();
#endif
extern void func_8012F660();

void func_80129F04(T *t) {
    s32 v;
    E *e;
    func_8012CA7C(SLOT_PTR(void, t->b), SLOT_PTR(void, t->x30), 0, 0);
    switch (SLOT_PTR(B, t->b)->st) {
    case 0:
        v = (-(SLOT_PTR(B, t->b)->h308 == 0x68 ? (SLOT_PTR(B, t->b)->f78 & 0x80) != 0 : (SLOT_PTR(B, t->b)->f78 & 0x80) == 0) & 3) | 1;
        e = SLOT_PTR(E, SLOT_PTR(B, t->b)->e);
        if (e->h4 != 0) {
            if (SLOT_PTR(B, t->b)->h308 == 0x68) {
                if (SLOT_PTR(B, t->b)->f78 & 0x80) {
                    e->h4 = 0x49;
                }
            } else if (!(SLOT_PTR(B, t->b)->f78 & 0x80)) {
                e->h4 = 0x1E;
            }
        }
#ifdef TARGET_PC
        func_800EBBB4((u8 *)SLOT_PTR(B, t->b)); /* PC: without e, which func_800EBBB4 does not take */
#else
        func_800EBBB4(t->b, e);
#endif
        func_8012F848(SLOT_PTR(void, t->b), func_80130878(SLOT_PTR(void, t->b), v), 2);
        SLOT_PTR(B, t->b)->st++;
        break;
    case 1:
#ifdef TARGET_PC
        /* PC: the N64 call passes no argument: t->b is still in a0, where the callee reads it. The PC passes it. */
        func_800EE1E4((u8 *)SLOT_PTR(B, t->b));
#else
        func_800EE1E4();
#endif
        func_8012F660(t, 0x480);
        break;
    }
}
