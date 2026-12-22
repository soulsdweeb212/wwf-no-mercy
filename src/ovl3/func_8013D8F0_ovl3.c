#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
/* PC: D_80159470 is no variable of its own: it is screen 14 of D_80158360. */
#define D_80159470 (D_80158360[14])
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0xE];
    u16 unk5A;
    u8 pad5C[4];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    void *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s32 unk10;
    Part *unk14;
} Menu;

extern Menu D_80159470;
#endif

s32 func_8013D8BC_ovl3(s32, s32);

s32 func_8013D8F0_ovl3(s32 arg0) {
    Menu *m = &D_80159470;
    Part *p = m->unk14;
    s32 i = 0;
    s32 n = 0;
    s32 flags = 0; /* never changed, but the ROM passes it from a register */

    for (; n < arg0; i++) {
        if (i >= 0x17) {
            break;
        }
        n += func_8013D8BC_ovl3(flags, i) != 0;
    }
    for (n = 0; n < 6; i++) {
        if (i >= 0x17) {
            break;
        }
        if (func_8013D8BC_ovl3(flags, i) != 0) {
            p->unk60 = i + 0x7B00;
            p->unk4A &= 0xFFF0;
            p++;
            n++;
        }
    }
    for (; n < 6; n++, p++) {
        p->unk4A |= 1;
    }
    for (i = 0, n = 0; i < 0x17; i++) {
        n += func_8013D8BC_ovl3(flags, i) != 0;
    }
    return n;
}
