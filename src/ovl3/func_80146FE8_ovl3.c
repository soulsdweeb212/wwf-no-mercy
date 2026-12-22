#include "common.h"

typedef struct {
    u8 pad0[0x12];
    u8 unk12;
    u8 unk13; /* 1 = another entry follows */
} Ent;

#ifdef TARGET_PC
/* PC: the entrants' paths are port_decls.h's MenuBracketPath (16 bytes on the N64, which this version steps through as
 * rows of four s32, 0x18 on the PC: the address of the steps takes 8 bytes). */
void func_80146FE8_ovl3(Ent *lines, MenuBracketPath *paths, s32 count, s32 side) {
    s32 i;

    i = 0;
    do {
        if (lines[i].unk12 == 2) {
            lines[i].unk12 = 0;
        }
    } while (lines[i++].unk13 == 1);
    for (i = 0; i < count; i++) {
        if (side == 0) {
            paths[i].unk0 = 0;
        }
        if (side == 1) {
            paths[i].unk4 = 0;
        }
    }
}
#else
void func_80146FE8_ovl3(Ent *arg0, s32 (*arg1)[4], s32 arg2, s32 arg3) {
    s32 i;

    i = 0;
    do {
        if (arg0[i].unk12 == 2) {
            arg0[i].unk12 = 0;
        }
    } while (arg0[i++].unk13 == 1);
    for (i = 0; i < arg2; i++) {
        if (arg3 == 0) {
            arg1[i][0] = 0;
        }
        if (arg3 == 1) {
            arg1[i][1] = 0;
        }
    }
}
#endif
