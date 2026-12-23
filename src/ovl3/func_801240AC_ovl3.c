#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    s32 unk0;
} Dummy;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[0x26];
} Obj;
#endif

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
    Obj *unk10;
    u8 pad14[0x124];
} Scene;

extern s16 D_800457A4;
extern u16 D_8014FD04[];
#ifndef TARGET_PC /* on PC, D_80158364 is a place in D_80158360 (port_decls.h), as below */
extern Scene D_80158364[];
#endif

s32 func_801240AC_ovl3(void) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < 8; i++) {
#ifdef TARGET_PC
        /* PC: D_80158364 is +0x4 of the first of the menu screens D_80158360 (port_decls.h's MenuScreen, 0x138 bytes
         * on the N64): D_80158364[k].unk0 is screen k's unk4, the chosen entry, and .unk10 its entries, unk14. */
        if (D_80158360[D_800457A4].unk14[D_80158360[D_800457A4].unk4].unk60 == D_8014FD04[i]) {
#else
        if (D_80158364[D_800457A4].unk10[D_80158364[D_800457A4].unk0].unk60 == D_8014FD04[i]) {
#endif
            r = i;
            break;
        }
    }
    return r;
}
