#include "common.h"

extern s32 func_8000FE4C(void *, s32, s32, s32, s32);
extern s16 D_80158F12;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158F18, and D_80158F2C is its work field */
extern char D_80158F18[];
extern u32 *D_80158F2C;
#endif

s32 func_800E57F8(u8 a, u8 b, u8 c, u8 d);

typedef struct B { u8 pad[0xA4]; s16 a4; u8 pad2[0xF0 - 0xA6]; u8 f0; u8 pad3[0x2F8 - 0xF1]; u8 f2f8; } B;
typedef struct A { s32 x; u8 pad[0x28]; SLOT_OF(B) p2c; SLOT_OF(B) p30; } A;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800ED5AC, func_800EE1E4 and func_8012CA7C */
extern s32 func_800ED5AC(void);
extern void func_800EE1E4(void *);
extern void func_8012CA7C(void *, void *, s32, s32);
#endif
extern void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80130878 */
extern void func_8012F848(void *, s32, s32);
extern s32 func_80130878(void *, s32);
#endif

void func_800E9534(A *arg0) {
    u8 t;
    B *q;
#ifdef TARGET_PC
    /* PC: the N64 call passes no argument: arg0 is still in a0, where the callee reads it. The PC passes it. */
    if (func_800ED5AC((struct C *)arg0) == 0) {
#else
    if (func_800ED5AC() == 0) {
#endif
        func_8012CA7C(SLOT_PTR(B, arg0->p2c), SLOT_PTR(B, arg0->p30), 0, 0);
        t = SLOT_PTR(B, arg0->p30)->f0;
        if (!(t & 1)) {
            q = SLOT_PTR(B, arg0->p2c);
            if (q->a4 == q->f2f8 && (t & 2)) {
                q->f0 |= 1;
                func_8012F848(SLOT_PTR(B, arg0->p2c), func_80130878(SLOT_PTR(void, arg0->p30), 1), 1);
            }
        }
        func_800EE1E4(SLOT_PTR(void, arg0->p2c));
        func_8012F660(arg0, 0x2480);
    }
}

