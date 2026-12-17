#include "common.h"

#ifdef TARGET_PC
void func_800DBE60(Gfx **, void *);
#else
s32 func_800DBE60(s32 *, s32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801531A4, the record that has all its fields */
extern s32 D_801531A4;
#endif
extern s16 D_801532B0;
extern s16 D_801532B2;

#ifdef TARGET_PC /* on PC, the display list's address takes 8 bytes: an s32 would keep half of it */
void func_800DB9D0(Gfx **arg0) {
    Gfx *sp10;
#else
void func_800DB9D0(s32 *arg0) {
    s32 sp10;
#endif

    if (D_801532B2 >= 0) {
        D_801532B0 = 1;
        sp10 = *arg0;
        func_800DBE60(&sp10, &D_801531A4);
        *arg0 = sp10;
    }
}
