#include "common.h"

typedef struct Title {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Title;

extern u8 D_801488B8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008184 (it takes two s32s) */
u8 *func_80008184(s32, s32, s32);
#endif
char *func_80112C6C_ovl3(char *, void *, s32);

/* func_80112DD8_ovl3 - name: statLineText(values, withAll)
 *
 * The text cache's copy of func_80112C6C_ovl3's line, kept under the number values[0] + values[1] * 100 +
 * values[2] * 10000 + (withAll + 1) * 1000000 and kind 0xE; a full cache gives D_801488B8.
 *
 * Terms:
 *   text cache  the main program's 40 entries of 0x58 bytes (func_80008184): a text kept under a pair of numbers; a new
 *               entry starts with the byte 0xFF, so its caller fills it once.
 *
 * Worth knowing:
 *   - The N64 also passes the first number as a third argument, which func_80008184 does not read.
 */
u8 *func_80112DD8_ovl3(Title *title, s32 arg1) {
    s32 id;
    u8 *p;

    id = title->unk0 + title->unk2 * 0x64 + title->unk4 * 0x2710;
#ifdef TARGET_PC
    /* PC: the N64 also passes id as a third argument (a2), which func_80008184 never reads. */
    p = func_80008184(id + (arg1 + 1) * 0xF4240, 0xE);
#else
    p = func_80008184(id + (arg1 + 1) * 0xF4240, 0xE, id);
#endif
    if (p == NULL) {
        return &D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112C6C_ovl3(p, title, arg1);
    }
    return p;
}
