#include "common.h"

typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
} Unk800F8B28;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
extern Unk800F8B28 *D_800F8B28[];

/* func_800E883C_ovl1 - name: drawScreenTexts(screen)
 *
 * Draws the fixed texts of screen screen (below 0x1A): the list D_800F8B28[screen], entries of key, x, y, a fourth
 * value and flags, ended by a key of 0, each through func_800DD5A4_ovl1.
 */
void func_800E883C_ovl1(u32 arg0) {
    Unk800F8B28 *p;

    if (arg0 < 0x1A) {
        for (p = D_800F8B28[arg0]; p->unk0 != 0; p++) {
            func_800DD5A4_ovl1(p->unk0, p->unk2, p->unk4, p->unk6, p->unk8);
        }
    }
}
