#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 and func_8012E040 */
extern s32 func_8012E040();
extern void func_800FCEB4();
#endif
extern f64 D_8014F320;
extern f64 D_8014F328;
extern void *D_8015A6F0;
#define P ((u8 *)D_8015A6F0)

s32 func_800FA7C8(void) {
    s32 a0;
    s32 v1;
    u8 *q;

    if (*(s32 *)(P + 0x48) == 0x13) {
        func_800FCEB4(0x37);
        return 1;
    }
    if (*(s16 *)(P + 0x4C) >= 0x64) {
        if (func_8012E040(0x1F4)) v1 = 2; else v1 = 1;
    }
    if (*(s16 *)(P + 0x4C) < 0x64) {
        if ((*(u16 *)(P + 0x82) & 1) && func_8012E040(0xFA)) {
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle */
            q = SLOT_PTR(u8, *(u32 *)(P + 0x88));
#else
            q = *(u8 **)(P + 0x88);
#endif
            if (*(u32 *)(q + 0xEC0) & 0x8000) { func_800FCEB4(4); return 1; }
            if (*(u32 *)(q + 0xEE4) & 0x8000) { func_800FCEB4(5); return 1; }
        }
        if (func_8012E040(0x384)) v1 = 2; else v1 = 1;
    }
    switch (v1) {
    case 1:
        a0 = 1;
        if (D_8014F320 < *(f32 *)(P + 0x60)) a0 = 0x30;
        break;
    case 2:
        a0 = 2;
        if (D_8014F328 < *(f32 *)(P + 0x60)) a0 = 0x30;
        break;
    default:
        return 0;
    }
    func_800FCEB4(a0);
    return 1;
}
