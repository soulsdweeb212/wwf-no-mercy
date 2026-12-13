#include "common.h"

typedef struct { char p0[0x18]; s32 st; char p1c[0x6E]; s16 h8A; char p8c[0x12]; s16 h9E; } B;
typedef struct { s32 id; char p4[0x28]; B *b; } T;
extern s32 D_8014DB60[];
extern s32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698, func_8012F848 and func_80130878 */
extern void func_800EC698();
extern s32 func_80130878();
extern void func_8012F848();
#endif
extern s32 func_8012069C();
extern void func_80121330();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
extern void func_8012C00C(B *, float);
#endif
extern void func_80122B18(B *);
extern void func_8012F660();

void func_8012394C(T *t) {
    s32 r;
    t->b->h8A |= 0x6000;
    switch (t->b->st) {
    case 0:
        func_800EC698(t->b, t->b->h9E, 0xCD);
        func_8012F848(t->b, func_80130878(t->b, 0), 3);
        t->b->st++;
    case 1:
        D_80162A7C &= ~D_8014DB60[t->id];
        r = func_8012069C(t->b, 0, 1);
        if (r != -1) {
            t->b->st++;
            func_80121330(t->b, r, 4);
        }
    case 2:
        func_8012C00C(t->b, 4.0f);
        func_80122B18(t->b);
        func_8012F660(t, 0);
        break;
    }
}
