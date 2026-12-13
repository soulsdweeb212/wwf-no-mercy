#include "common.h"

extern u8 D_8007B098[];
extern u8 D_8007AC40[];
extern s32 D_800500B8[];
extern s32 D_800500BC[];
extern s32 D_800500C0[];
extern u8 D_8007D78C;
extern u8 D_80050890[];
extern f64 D_80055D10;
extern f64 D_80055D18;
extern f32 D_8007D780;
extern f32 D_8007D784;
extern f32 D_8007D788;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038AC0 */
void func_80038AC0(void *, s32, s32, s32);
#endif

void func_8001B190(s32 n);

void func_8001B1D8(s32 n);

void func_8001B0B8(void) {
    u8 *q;
#ifdef TARGET_PC
    /* PC: the three words are floats. The N64 passes their bits in a1 to a3 to func_80038AC0, which reads them as
     * floats; a PC passes floats in registers of their own, so it needs their type. */
    f32 a1, a2, a3;
#else
    s32 a1, a2, a3;
#endif
    s32 off;
    s32 i;
    u8 *r;
    q = D_8007AC40;
    i = 0;
    r = D_8007AC40 + 0x18;
    off = 0;
    do {
#ifdef TARGET_PC
        a1 = *(f32 *)((u8 *)D_800500B8 + off);
#else
        a1 = *(s32 *)((u8 *)D_800500B8 + off);
#endif
#ifdef TARGET_PC
        a2 = *(f32 *)((u8 *)D_800500BC + off);
#else
        a2 = *(s32 *)((u8 *)D_800500BC + off);
#endif
#ifdef TARGET_PC
        a3 = *(f32 *)((u8 *)D_800500C0 + off);
#else
        a3 = *(s32 *)((u8 *)D_800500C0 + off);
#endif
        off += 0xC;
#ifdef TARGET_PC
        func_80038AC0(q + 0x1C, a1, a2, a3);
#else
        func_80038AC0(q + 0x1C, a1, a2, a3);
#endif
        i += 1;
        q += 0xDC;
        *r &= 0x7F;
        r += 0xDC;
    } while (i < 4);
    D_8007D78C = 0;
}

