#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Save;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 (with byte pointers) */
char *func_80007F94(char *, char *);
#endif
char *func_800096D0(char *, s32, s32);
extern Save D_800A9478;

char *func_80113064_ovl3(char *p, s32 arg1) {
    p = func_800096D0(p, (arg1 & 0xFF) + 1, 0);
#ifdef TARGET_PC
    /* PC: port_decls.h declares func_80007F94 with u8 pointers; this file's texts are char, the same bytes. */
    if (D_800A9478.unk104 & 2) {
        p = (char *)func_80007F94((u8 *)p, (u8 *)"\x83\x60\x81\x5b\x83\x80\x96\xda");
    } else {
        p = (char *)func_80007F94((u8 *)p, (u8 *)"\x90\x6c\x96\xda");
    }
#else
    if (D_800A9478.unk104 & 2) {
        p = func_80007F94(p, "\x83\x60\x81\x5b\x83\x80\x96\xda");
    } else {
        p = func_80007F94(p, "\x90\x6c\x96\xda");
    }
#endif
    return p;
}
