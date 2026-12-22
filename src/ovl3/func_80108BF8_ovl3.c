#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} S800A9478;

#ifdef TARGET_PC
/* PC: the entry, its definition and the screen are port_decls.h's MenuEntry, MenuEntryDef and MenuScreen. */
typedef MenuEntryDef Sub;
typedef MenuEntry Obj;
typedef MenuScreen Arg;
#else
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Sub;

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    Sub *unk64;
} Obj;

typedef struct {
    s32 unk0;
    s16 unk4;
} Arg;
#endif

extern S800A9478 D_800A9478;

s32 func_80108BF8_ovl3(s32 arg0, Obj *arg1, Arg *arg2, s32 flags) {
    u16 x = arg1->unk60;
    s32 id = arg2->unk4;
    s32 k = x & 0x3F;
    s32 hi = x & 0xFF00;

    if (arg0 == id) {
        flags |= 2;
    }
    if (arg1->unk64->unk10 == id) {
        flags |= 8;
    }
    if (hi == 0x1300) {
        if (k == D_800A9478.unk116) {
            flags |= 2;
        } else if (k == D_800A9478.unk118) {
            flags |= 2;
        }
    }
    return flags;
}
