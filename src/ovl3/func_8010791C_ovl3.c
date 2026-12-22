#include "common.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    s16 unk4[4];
} Row;

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry and MenuEntryDef. */
typedef MenuEntryDef Info;
typedef MenuEntry Man;
#else
typedef struct {
    u8 pad0[0xE];
    u8 unkE;
    u8 unkF;
    u8 pad10[4];
    u16 unk14;
} Info;

typedef struct {
    u8 pad0[0x5E];
    u16 unk5E;
    u8 pad60[4];
    Info *unk64;
} Man;
#endif

#ifdef TARGET_PC
/* PC: D_8014BAA0 is +0x8 of the first row of D_8014BA98, the entries' looks (12 bytes a row on the N64, port_decls.h's
 * MenuEntryStyle); the N64 reads +0xA of row k through it. */
extern MenuEntryStyle D_8014BA98[];
#else
extern Row D_8014BAA0[];
#endif

void func_8010791C_ovl3(Man *arg0, s32 arg1) {
#ifdef TARGET_PC /* PC: +0xA of row k of D_8014BA98, as above */
    arg0->unk5E = D_8014BA98[arg0->unk64->unkE].unkA;
#else
    arg0->unk5E = D_8014BAA0[arg0->unk64->unkE].unk2;
#endif
    if (arg0->unk64->unk14 & 0x400) {
        arg0->unk5E -= 3;
    }
    arg0->unk5E += arg1;
}
