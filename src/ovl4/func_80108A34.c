#include "common.h"

typedef struct { char pad[0x68]; f32 x; s16 y; } S8C;
typedef struct { char pad[0x8C]; SLOT_OF(S8C) p; } S;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC and func_8012E1E4 */
f32 func_800FD5FC(s32, void *);
u32 func_8012E1E4(void *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(s32, s32);
#endif
extern f64 D_801504C0;
extern f64 D_801504C8;
extern f64 D_801504D0;
#ifdef TARGET_PC
extern struct Obj_80131C40 *D_80159618; /* PC: an address, 8 bytes wide */
#else
extern s32 D_80159618;
#endif
extern char D_80159674[];
extern S *D_8015A6F0;
extern char D_8016B9C0[];

s32 func_80108A34(s32 arg0) {
    s32 w;
    s32 v;
    s32 s1;
    f32 b;
    f32 a;
    s1 = arg0 + SLOT_PTR(S8C, D_8015A6F0->p)->y;
    v = func_8012E1E4(D_80159674, D_8016B9C0);
    a = func_800FD5FC(v / 2, D_8016B9C0);
    b = func_80131C40(D_80159618, 8);
    w = (a - D_801504C0) / b;
    w += 0x12;
    a = SLOT_PTR(S8C, D_8015A6F0->p)->x + D_801504C8;
    a = D_801504D0 - a;
    w = (s32)((f32)w + a / b);
    return w - s1;
}
