#include "common.h"

typedef struct { char p0[0x18]; s32 st; } B;
typedef struct { s32 id; char p4[0x28]; B *b; } T;
extern s32 D_8014DB60[];
extern s32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848();
#endif
extern void func_800EC880();
extern s32 func_8012069C();
extern void func_80121330();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
extern void func_8012C00C(B *, float);
extern void func_8012C928(B *, float, int, int);
#endif
extern void func_8012F660();

void func_80124720(T *t) {
    s32 r;
    switch (t->b->st) {
    case 0:
        func_8012F848(t->b, 0x330B, 3);
        func_800EC880(t->b, 0x49);
        t->b->st++;
        break;
    case 1:
        D_80162A7C &= ~D_8014DB60[t->id];
        r = func_8012069C(t->b, 0, 0x1B);
        if (r != -1) {
            t->b->st++;
            func_80121330(t->b, r, 0x200000);
        }
    case 2:
        func_8012C00C(t->b, 2.0f);
        func_8012C928(t->b, 2.0f, 0, 2);
        func_8012F660(t, 0);
        break;
    }
}
