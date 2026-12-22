#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[3];
    s16 unk50;
    u8 pad52[0xE];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[0x1C];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    Part *unk14;
} Menu;
#endif

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    u8 pad116[0x26A];
    u8 unk380[16];
} Game;

extern Game D_800A9478;

extern u8 D_8014FD90[];
#ifdef TARGET_PC
/* PC: D_801596E0 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801596E0 (D_80158360[16])
#else
extern Menu D_801596E0;
#endif

s32 func_8010BE34_ovl3(Menu *, s32);

s32 func_8012F9A8_ovl3(s32 arg0) {
    Menu *m = &D_801596E0;
    Part *p = m->unk14;
    s32 i;
    u8 n;

    if (arg0 < 0) {
        for (i = 0; i < D_800A9478.unk114; i++, p++) {
            p->unk4A &= 0xFFF7;
        }
        return m->unk4;
    }
    for (i = 0; i < D_800A9478.unk114; i++, p++) {
        n = D_800A9478.unk380[p->unk60 & 0xF];
        if (n == arg0 || D_8014FD90[arg0 * 2 + 1] < n || n < D_8014FD90[arg0 * 2]) {
            p->unk4A |= 8;
        } else {
            p->unk4A &= 0xFFF7;
        }
    }
    return func_8010BE34_ovl3(m, 0x400);
}
