#include "common.h"

typedef struct { s16 p0; s16 p2; s16 h4; } E;
typedef struct { char p0[0x18]; s32 st; char p1c[0x5C]; u32 f78; char p7c[0x28C]; s16 h308; char p30a[6]; E *e; } B;
typedef struct { char p0[0x2C]; B *b; s32 x30; } T;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C, func_8012F848 and func_80130878 */
extern void func_8012CA7C();
extern s32 func_80130878();
extern void func_8012F848();
#endif
extern void func_800EBBB4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
extern void func_800EE1E4();
#endif
extern void func_8012F660();

void func_80129F04(T *t) {
    s32 v;
    E *e;
    func_8012CA7C(t->b, t->x30, 0, 0);
    switch (t->b->st) {
    case 0:
        v = (-(t->b->h308 == 0x68 ? (t->b->f78 & 0x80) != 0 : (t->b->f78 & 0x80) == 0) & 3) | 1;
        e = t->b->e;
        if (e->h4 != 0) {
            if (t->b->h308 == 0x68) {
                if (t->b->f78 & 0x80) {
                    e->h4 = 0x49;
                }
            } else if (!(t->b->f78 & 0x80)) {
                e->h4 = 0x1E;
            }
        }
        func_800EBBB4(t->b, e);
        func_8012F848(t->b, func_80130878(t->b, v), 2);
        t->b->st++;
        break;
    case 1:
#ifdef TARGET_PC
        /* PC: the N64 call passes no argument: t->b is still in a0, where the callee reads it. The PC passes it. */
        func_800EE1E4((u8 *)t->b);
#else
        func_800EE1E4();
#endif
        func_8012F660(t, 0x480);
        break;
    }
}
