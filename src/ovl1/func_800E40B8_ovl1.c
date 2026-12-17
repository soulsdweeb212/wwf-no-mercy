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

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800082A8 */
void func_800082A8(s32, s32, u8 *, s32 *);
#endif
s32 func_8000AE78(s32);
extern u8 D_800F5E38[];

/* func_800E40B8_ovl1 - name: packEntry(packed, entry)
 *
 * The other way of unpackEntry (func_800E3F64_ovl1); the numbers go through func_8000AE78.
 */
void func_800E40B8_ovl1(void *arg0, Ent *arg1) {
    u8 *p = arg0;
    s32 bit = 0;
    s32 i;
    s32 x;

    bzero(p, 9);
    func_800082A8(arg1->unkE, D_800F5E38[0], p, &bit);
    for (i = 0; i < 4; i++) {
        func_800082A8(func_8000AE78(arg1->unk2[i]), D_800F5E38[i * 2 + 1], p, &bit);
        func_800082A8(arg1->unkA[i], D_800F5E38[i * 2 + 2], p, &bit);
    }
    func_800082A8(arg1->unk1C, D_800F5E38[9], p, &bit);
    func_800082A8(arg1->unk1D, D_800F5E38[10], p, &bit);
    func_800082A8(arg1->unk1E, D_800F5E38[11], p, &bit);
    if (arg1->unkE == 2 && arg1->unk1E != 5) {
        x = func_8000AE78(arg1->unk20);
    } else {
        x = arg1->unk20;
    }
    func_800082A8(x, D_800F5E38[12], p, &bit);
}
