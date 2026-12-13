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
     * than on the N64. */
    u8 *e = D_8006A224[D_80069F20[a].anim - 11737].b;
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
