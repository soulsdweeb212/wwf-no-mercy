#include "common.h"

typedef struct Ent {
    char pad0[0x264];
    s16 unk264;
    char pad266[4];
    u16 unk26A;
    s16 unk26C;
    char pad26E[0x41];
    s8 unk2AF[0x3D];
    char pad2EC[4];
    s16 unk2F0;
} Ent;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AA24, func_8000B530 and func_8001AC44 */
s32 func_8000AA24(s16, s16);
s32 func_8000B530(s16, s16);
void func_8001AC44(s32, void *);
#endif

/* func_80110340_ovl2 - name: setUpWrestlerLooks(wrestler)
 *
 * Unpacks the looks of the wrestler's id and costume (+0x264, +0x26C) from its costume record (func_8000B530, +0x31)
 * into +0x2AF (func_8001AC44), stores func_8000AA24's answer at +0x2F0, and clears +0x2B8 unless bit 2 of +0x26A is
 * set.
 */
void func_80110340_ovl2(Ent *ent) {
    func_8001AC44(func_8000B530(ent->unk264, ent->unk26C) + 0x31, ent->unk2AF);
    ent->unk2F0 = func_8000AA24(ent->unk264, ent->unk26C);
    if (!(ent->unk26A & 4)) {
        ent->unk2AF[9] = 0;
    }
}
