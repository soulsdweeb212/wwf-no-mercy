#include "common.h"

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

s32 func_80107968_ovl3(Man *arg0, s32 arg1) {
    switch (arg0->unk64->unkF & 0xF) {
        case 2:
        case 6:
        case 0x17:
            return arg1;
        case 1:
        case 5:
            return arg1 * 128;
        default:
            return arg1 * 64;
    }
}
