#include "common.h"

typedef struct { u8 pad0[0xD0]; s16 cnt; u8 pad1[0x10C-0xD2]; s32 v; u8 pad2[0x288-0x110]; u8 q[0x10]; s32 w; } B;
typedef struct { u8 pad0[0x2C]; SLOT_OF(B) p; } A;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_80131BD0 */
s32 func_8012E13C(s32, s32);
void func_80131BD0(void *, void *);
#endif
s32 func_80133C58(A *arg0) {
    if (SLOT_PTR(B, arg0->p)->cnt < 6) {
        func_80131BD0(SLOT_PTR(void, arg0->p), SLOT_PTR(B, arg0->p)->q);
        SLOT_PTR(B, arg0->p)->v = func_8012E13C(SLOT_PTR(B, arg0->p)->v, SLOT_PTR(B, arg0->p)->w);
        SLOT_PTR(B, arg0->p)->cnt++;
        return 0;
    }
    return 1;
}
