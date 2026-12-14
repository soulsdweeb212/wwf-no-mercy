#include "common.h"

extern s32 D_800A9950;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 */
s32 func_801128C8(void *, void *, s32);
#endif

s32 func_80120398(u8 *a);

#ifdef TARGET_PC
/* PC: the same code; the field at 0x2E4 holds a handle, and rec is the address behind it. */
void func_8012906C(u8 *a, u8 *b, s32 c) {
    if (((a[0xEE] & 4) || !(b[0xEE] & 4)) && !(a[0xF0] & 8)) {
        u8 *rec = SLOT_TO_PTR(*(u32 *)(a + 0x2E4));
        if (*(s32 *)(rec + 0x34) & 0x1000) {
            c = 0xC030;
        }
        if (c & 0xC030) {
            if (func_801128C8((struct Man *)a, (struct Man *)b, 1) != 0
                && (!(a[0xE9] & 1) || (*(s32 *)(rec + 0x34) & 0x1000))) {
                a[0xF0] |= 4;
            }
            a[0xF0] |= 8;
        }
    }
}
#else
void func_8012906C(u8 *a, u8 *b, s32 c) {
    if (((a[0xEE] & 4) || !(b[0xEE] & 4)) && !(a[0xF0] & 8)) {
        if (*(s32 *)(*(u8 **)(a + 0x2E4) + 0x34) & 0x1000) {
            c = 0xC030;
        }
        if (c & 0xC030) {
            if (func_801128C8(a, b, 1) != 0 && (!(a[0xE9] & 1) || (*(s32 *)(*(u8 **)(a + 0x2E4) + 0x34) & 0x1000))) {
                a[0xF0] |= 4;
            }
            a[0xF0] |= 8;
        }
    }
}
#endif
