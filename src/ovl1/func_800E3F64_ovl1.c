#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 unkE;
    u8 padF[0xD];
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u16 unk20;
} Ent;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008350 and func_8000AE38 */
s32 func_80008350(s32, u8 *, s32 *);
s32 func_8000AE38(s32);
#endif
extern u8 D_800F5E38[];

/* func_800E3F64_ovl1 - name: unpackEntry(packed, entry)
 *
 * Unpacks a 9-byte entry of bit stream (13 fields, widths in D_800F5E38) into a 0x22-byte record; its four wrestler
 * numbers, and the last field when the kind (+0x0E) is 2 and +0x1E is not 5, go through func_8000AE38.
 */
void func_800E3F64_ovl1(void *arg0, Ent *arg1) {
    u8 *p = arg0;
    s32 bit = 0;
    s32 i;
    s32 x;

    arg1->unkE = func_80008350(D_800F5E38[0], p, &bit);
    for (i = 0; i < 4; i++) {
        arg1->unk2[i] = func_8000AE38(func_80008350(D_800F5E38[i * 2 + 1], p, &bit));
        arg1->unkA[i] = func_80008350(D_800F5E38[i * 2 + 2], p, &bit);
    }
    arg1->unk1C = func_80008350(D_800F5E38[9], p, &bit);
    arg1->unk1D = func_80008350(D_800F5E38[10], p, &bit);
    arg1->unk1E = func_80008350(D_800F5E38[11], p, &bit);
    x = func_80008350(D_800F5E38[12], p, &bit);
    if (arg1->unkE == 2 && arg1->unk1E != 5) {
        arg1->unk20 = func_8000AE38(x);
    } else {
        arg1->unk20 = x;
    }
}
