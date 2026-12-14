#include "common.h"

typedef struct B { char p[0xCC]; u16 cc; char q[0x10C-0xCE]; s32 v10c; } B;
typedef struct A { s32 f0; char p[0x18-4]; s32 f18; char q[0x2C-0x1C]; SLOT_OF(struct C) c; SLOT_OF(B) d; } A;
typedef struct C { char p[0x18]; s32 f18; char q[0x78-0x1C]; s32 f78; char r[0xCC-0x7C]; s16 cc; } C;
extern s32 D_8014D208[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 and func_80130878 */
s32 func_80130878(void *, s32);
s32 func_800EC698(void *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
s32 func_800EC990(void *, void *, s32);
#endif
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
s32 func_8012F848(void *, s32, s32);
s32 func_80134420(void *, s32, s32);
#endif
s32 func_801356A4(void *, s32);

void func_800EA8FC(A *a) {
    s32 v;
    switch (SLOT_PTR(struct C, a->c)->f18) {
    case 0:
        SLOT_PTR(struct C, a->c)->cc = SLOT_PTR(B, a->d)->cc;
        if (func_8012E0DC(func_8012E294(SLOT_PTR(B, a->d)->v10c, D_8014D208[SLOT_PTR(struct C, a->c)->cc])) < 0x400) {
            v = 0x8D;
        } else {
            v = 0x8E;
            SLOT_PTR(struct C, a->c)->f78 |= 0x80;
        }
        func_800EC698(SLOT_PTR(struct C, a->c), a->f0, v);
        func_8012F848(SLOT_PTR(struct C, a->c), func_80130878(SLOT_PTR(void, a->c), 0), 2);
        func_800EC990(SLOT_PTR(struct C, a->c), SLOT_PTR(B, a->d), 0);
        func_80134420(SLOT_PTR(struct C, a->c), 0, 0);
        SLOT_PTR(struct C, a->c)->f18++;
    case 1:
        func_801356A4(SLOT_PTR(struct C, a->c), 0);
        func_8012F660(a, 0x2400);
    }
}
