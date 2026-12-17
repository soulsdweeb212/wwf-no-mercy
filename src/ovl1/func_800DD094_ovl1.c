#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the types of the definitions of func_800DC8B8_ovl1 and func_800DCF74_ovl1 (port_decls.h declares
 * func_800DC6F0_ovl1). The text is a MenuKey, and the place and flags are s32 there, s16 and u16 here. */
void func_800DC8B8_ovl1(Gfx **, MenuKey, s32, s32, s32, s32, s32);
void func_800DCF74_ovl1(Gfx **, MenuKey, s32, s32, s32, s32, s32);
#else
void func_800DC6F0_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);
void func_800DC8B8_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);
void func_800DCF74_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);
#endif

/* func_800DD094_ovl1 - name: drawTextStyled(gfx, text, x, y, fade, flags, place)
 *
 * Draws a text in one of four ways chosen by place & 0x3000: 0x1000 grows it in as fade rises (scale 0x140 - fade / 4),
 * 0x2000 shrinks it in (0x300 - fade * 2), 0x3000 wipes it in (func_800DCF74_ovl1), otherwise func_800DC6F0_ovl1.
 */
#ifdef TARGET_PC
/* PC: text is a MenuKey (port_decls.h), passed on as it is. */
void func_800DD094_ovl1(Gfx **arg0, MenuKey text, s16 arg2, s16 arg3, s32 arg4, u16 arg5, u16 arg6) {
    Gfx *g = *arg0;

    switch (arg6 & 0x3000) {
    case 0x1000:
        func_800DC8B8_ovl1(&g, text, arg2, arg3, 0x140 - arg4 / 4, arg5, arg6);
        break;
    case 0x2000:
        func_800DC8B8_ovl1(&g, text, arg2, arg3, 0x300 - arg4 * 2, arg5, arg6);
        break;
    case 0x3000:
        func_800DCF74_ovl1(&g, text, arg2, arg3, arg4, arg5, arg6);
        break;
    default:
        func_800DC6F0_ovl1(&g, text, arg2, arg3, (arg6 & 0x20) ? 0xFF : arg4, arg5, arg6);
        break;
    }
    *arg0 = g;
}
#else
void func_800DD094_ovl1(Gfx **arg0, s32 arg1, s16 arg2, s16 arg3, s32 arg4, u16 arg5, u16 arg6) {
    Gfx *g = *arg0;

    switch (arg6 & 0x3000) {
    case 0x1000:
        func_800DC8B8_ovl1(&g, arg1, arg2, arg3, 0x140 - arg4 / 4, arg5, arg6);
        break;
    case 0x2000:
        func_800DC8B8_ovl1(&g, arg1, arg2, arg3, 0x300 - arg4 * 2, arg5, arg6);
        break;
    case 0x3000:
        func_800DCF74_ovl1(&g, arg1, arg2, arg3, arg4, arg5, arg6);
        break;
    default:
        func_800DC6F0_ovl1(&g, arg1, arg2, arg3, (arg6 & 0x20) ? 0xFF : arg4, arg5, arg6);
        break;
    }
    *arg0 = g;
}
#endif
