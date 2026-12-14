#include "common.h"

extern s16 D_80069F24;
extern s16 D_80069F26;
extern s32 D_80047FF4;
extern void *D_8006A220;
extern struct E24 { u8 b[0x24]; } *D_8006A224;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000062C, func_800007D4, func_8000093C and func_80003BD0 */
extern s32 func_8000062C(s32, void *, s32);
extern void *func_800007D4(s32);
extern s32 func_8000093C(void *);
extern s32 func_80003BD0(s32 *, s32);
#endif

void func_800119A4(void);

u8 func_80011AE8(s16 a) {
#ifdef TARGET_PC
    /* PC: D_80069F24 and D_80069F26 are fields of D_80069F20's records (port_decls.h, AnimChannel), which are larger
     * than on the N64. func_80011D64 gives every man the animation -1, which stays until his next frame. When a match
     * ends in the very frame in which the men change the arena, its last frame asks for it here. The N64 then reads
     * 0x672A8 bytes before the table, inside another block of its heap, and takes what that block holds; on the PC
     * nothing need be there. Zeros stand for an animation that asks for no camera of its own. */
    static u8 none[0x24];
    u8 *e = D_80069F20[a].anim < 11737 ? none : D_8006A224[D_80069F20[a].anim - 11737].b;
#else
    u8 *e = D_8006A224[*(s16 *)((char *)&D_80069F24 + a * 0xC0) - 11737].b;
#endif
    u8 t = e[0xD];
#ifdef TARGET_PC
    if (t != 0 && D_80069F20[a].frame >= t) {
#else
    if (t != 0 && *(s16 *)((char *)&D_80069F26 + a * 0xC0) >= t) {
#endif
        return e[0xE];
    }
    return e[0] >> 4;
}
