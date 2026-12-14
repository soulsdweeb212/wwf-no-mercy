#include "common.h"

typedef struct { char p0[0x18]; s32 st; } B;
typedef struct { s32 id; char p4[0x28]; SLOT_OF(B) b; } T;
extern s32 D_8014DB60[];
extern s32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848();
#endif
#ifdef TARGET_PC /* on PC, with parameters */
extern void func_800EC880(void *, s32);
extern s32 func_8012069C(B *, s32, s32);
extern void func_80121330(B *, s32, u32);
#else
extern void func_800EC880();
extern s32 func_8012069C();
extern void func_80121330();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
extern void func_8012C00C(B *, float);
extern void func_8012C928(B *, float, int, int);
#endif
extern void func_8012F660();

void func_80124720(T *t) {
    s32 r;
    switch (SLOT_PTR(B, t->b)->st) {
    case 0:
        func_8012F848(SLOT_PTR(void, t->b), 0x330B, 3);
        func_800EC880(SLOT_PTR(B, t->b), 0x49);
        SLOT_PTR(B, t->b)->st++;
        break;
    case 1:
        D_80162A7C &= ~D_8014DB60[t->id];
        r = func_8012069C(SLOT_PTR(B, t->b), 0, 0x1B);
        if (r != -1) {
            SLOT_PTR(B, t->b)->st++;
            func_80121330(SLOT_PTR(B, t->b), r, 0x200000);
        }
    case 2:
        func_8012C00C(SLOT_PTR(void, t->b), 2.0f);
        func_8012C928(SLOT_PTR(void, t->b), 2.0f, 0, 2);
        func_8012F660(t, 0);
        break;
    }
}
