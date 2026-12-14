#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012F848 */
extern s32 func_8012F848(void *, s32, s32);
extern s32 func_8012C928(void *, s32, s32, s32);
#endif
extern s32 func_8012F660(void *, s32);
extern s32 D_80146C28;
extern s32 D_80146C30;
extern f64 D_8014EA28;

#ifdef TARGET_PC
void func_800EFE90(char *arg0) {
    /* PC: the task holds a 4-byte handle for the man's address, and the man one for the list's. */
    char *o = SLOT_TO_PTR(*(u32 *)(arg0 + 0x2C));

    switch (*(s32 *)(o + 0x18)) {
    case 0:
        func_8012F848(o, 0x3233, 0xE);
        *(s16 *)(o + 0xD0) = 0xC;
        *(u32 *)(o + 0x350) = PTR_TO_SLOT((*(s32 *)(o + 0x60) & 1) ? &D_80146C30 : &D_80146C28);
        *(s32 *)(o + 0x18) = *(s32 *)(o + 0x18) + 1;
        break;
    case 1: {
        s16 n = *(s16 *)(o + 0xD0);
        if (n > 0) {
            f64 f = *(f32 *)(o + 0x100);
            *(f32 *)(o + 0x100) = f + (D_8014EA28 - f) / (f64)n;
            *(u16 *)(o + 0xD0) = *(u16 *)(o + 0xD0) - 1;
        }
        if (*(s16 *)(o + 0xA4) > *(u8 *)(o + 0x2F9)) {
            *(s16 *)(o + 0x82) = 1;
            /* PC: the N64 passes 4.0f as its bits, 0x40800000, in a1. The PC must pass the float itself. */
            func_8012C928(o, 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(arg0, 0x266);
        break;
    }
    }
}
#else
void func_800EFE90(char *arg0) {
    char *o = *(char **)(arg0 + 0x2C);
    switch (*(s32 *)(o + 0x18)) {
    case 0:
        func_8012F848(o, 0x3233, 0xE);
        *(s16 *)(*(char **)(arg0 + 0x2C) + 0xD0) = 0xC;
        if (*(s32 *)(*(char **)(arg0 + 0x2C) + 0x60) & 1) {
            *(s32 **)(*(char **)(arg0 + 0x2C) + 0x350) = &D_80146C30;
        } else {
            *(s32 **)(*(char **)(arg0 + 0x2C) + 0x350) = &D_80146C28;
        }
        *(s32 *)(*(char **)(arg0 + 0x2C) + 0x18) = *(s32 *)(*(char **)(arg0 + 0x2C) + 0x18) + 1;
        break;
    case 1: {
        s16 n = *(s16 *)(o + 0xD0);
        if (n > 0) {
            f64 f = *(f32 *)(o + 0x100);
            *(f32 *)(o + 0x100) = f + (D_8014EA28 - f) / (f64)n;
            *(u16 *)(*(char **)(arg0 + 0x2C) + 0xD0) = *(u16 *)(*(char **)(arg0 + 0x2C) + 0xD0) - 1;
        }
        o = *(char **)(arg0 + 0x2C);
        if (*(s16 *)(o + 0xA4) > *(u8 *)(o + 0x2F9)) {
            *(s16 *)(o + 0x82) = 1;
            func_8012C928(*(char **)(arg0 + 0x2C), 0x40800000, 0, 0xFFFFE);
        }
        func_8012F660(arg0, 0x266);
        break;
    }
    }
}
#endif
