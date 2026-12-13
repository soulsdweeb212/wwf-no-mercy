#include "common.h"

typedef struct { char p0[0x18]; s32 st; char p1c[0x8]; s32 f24; char p28[0x7C]; s16 hA4; char pa6[0x24A]; u8 f2F0; } B;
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
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 */
extern void func_800EBA84();
#endif

void func_80123A78(T *t) {
    s32 r;
    switch (t->b->st) {
    case 0:
        func_800EC698(t->b, t->id, 0xD9);
        func_8012F848(t->b, func_80130878(t->b, 0), 3);
        t->b->st++;
    case 1:
        D_80162A7C &= ~D_8014DB60[t->id];
        if (t->b->hA4 < (t->b->f2F0 >> 1)) {
            func_800EBA84(t->b, t->b->f24, 0x16, 0);
        } else if (t->b->hA4 < t->b->f2F0) {
            func_800EBA84(t->b, t->b->f24, 0xB, 0);
        }
        r = func_8012069C(t->b, 0, 1);
        if (r != -1) {
            t->b->st++;
            func_80121330(t->b, r, 0x100);
        }
    case 2:
        func_8012C00C(t->b, 2.0f);
        func_80122B18(t->b);
        func_8012F660(t, 0);
        break;
    }
}
