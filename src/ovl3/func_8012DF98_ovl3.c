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

extern s8 D_80150008[];
extern s8 D_80150010[];
extern s8 D_80150018[];
extern s8 D_80150020[];
extern s8 D_8015002C[];
extern s8 D_8014FFF8[];
extern s8 D_8014FFF0[];
extern s8 D_80150000[];
#ifdef TARGET_PC
/* PC: D_80158AB0 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158AB0 (D_80158360[6])
#else
extern Menu D_80158AB0;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_8012DE88_ovl3(Part *, s8 *, s32);
void func_8012DD2C_ovl3(s32, s32);

s32 func_8012DF98_ovl3(void) {
    Menu *m = &D_80158AB0;
    Part *p = m->unk14;
    s8 *tab;

    if (func_801091F0_ovl3() == 4) {
        if (D_800A9478.unk104 & 1) {
            tab = D_80150008;
        } else if (D_800A9478.unk104 & 4) {
            tab = D_80150010;
        } else {
            tab = D_80150018;
        }
    } else if (D_800A9478.unk104 & 0x200) {
        tab = D_8015002C;
    } else if (D_800A9478.unk104 & 4) {
        tab = D_8014FFF8;
    } else if (D_800A9478.unk104 & 2) {
        tab = D_80150020;
    } else if (D_800A9478.unk104 & 8) {
        tab = D_80150000;
    } else {
        tab = D_8014FFF0;
    }
    func_8012DE88_ovl3(p, tab, 8);
    m->unk4 = 0;
    func_8012DD2C_ovl3(6, 1);
    return 6;
}
