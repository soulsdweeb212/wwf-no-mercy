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
