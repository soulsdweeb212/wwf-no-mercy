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
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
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
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    u8 pad0[0x10C];
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
} S800A9478;

s32 func_8010A908_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AEC8 */
s32 func_8000AEC8(s32, s32);
#endif
s32 func_801373E4_ovl3(s32);
s32 func_801370FC_ovl3(s32);
s32 func_801372D8_ovl3(s32);
s32 func_80137064_ovl3(s32);
extern S800A9478 D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern s32 D_8015B80C;

/* func_80137468_ovl3 - name: fillTeamMembersMenu(menu)
 *
 * Fills the 9 entries of menu menu of D_80158360 with the members of team +0x10E of the match settings (or, when
 * D_8015B80C is 0x83, with ids 0xA01 and up), each with its place (func_8010A908_ovl3) and id (+0x62); hides the rest.
 *
 * Terms:
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 */
void func_80137468_ovl3(s32 arg0) {
    Part *p = D_80158360[arg0].unk14;
    s32 n = 0;
    s32 i;
    s32 id;
    s32 k;
    s32 j;

    for (i = 0; i < 9; i++) {
        p->unk60 = ((i & 0xF) << 4) | 0x3000;
        if (D_8015B80C == 0x83) {
            j = i + 0xA01;
            id = (arg0 - 0x1A) * 9 + j;
            p->unk4A &= 0xFFF0;
            k = func_8010A908_ovl3(id);
            p->unk62 = id;
            p->unk4A &= 0xFFFB;
            p->unk60 |= k;
            p++;
            n++;
        } else {
            id = func_8000AEC8(D_800A9478.unk10E, i);
            if (id != 0 && func_801373E4_ovl3(id) != 0 && func_801370FC_ovl3(id) != 0) {
                p->unk4A &= 0xFFF0;
                k = func_8010A908_ovl3(id);
                if (k < 0) {
                    p->unk4A |= 4;
                    p->unk60 |= func_801372D8_ovl3(id);
                } else {
                    p->unk4A &= 0xFFFB;
                    p->unk60 |= k;
                }
                p->unk62 = id;
                p->unk54 = 0xFF;
                if (func_80137064_ovl3(id) == 0) {
                    p->unk4A |= 4;
                }
                p++;
                n++;
            }
        }
    }
    for (; n < 9; n++, p++) {
        p->unk60 = 0x3000;
        p->unk62 = 0;
        p->unk4A &= 0xFFFB;
        p->unk4A |= 1;
    }
}
