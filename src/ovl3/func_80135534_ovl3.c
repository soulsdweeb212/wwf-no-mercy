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
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
} S800A9478;

void func_80135180_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_8012DE88_ovl3(Part *, s8 *, s32);
void func_8012DD2C_ovl3(s32, s32);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8010AE4C_ovl3 (it returns the address of a text). func_8000A358 takes a text as an
 * integer as wide as a pointer, as its definition says (src/main/func_8000A358.c). */
s32 func_8000A358(uptr text, u16 flags);
#else
s32 func_8010AE4C_ovl3(s32);
void func_8000A358(s32, s32);
#endif
extern S800A9478 D_800A9478;
#ifdef TARGET_PC
/* PC: D_8015A1D8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_8015A1D8 (D_80158360[25])
#else
extern Menu D_8015A1D8;
#endif
extern s8 D_8014FFF0[];
extern s8 D_8014FFF8[];
extern s8 D_80150000[];
extern s8 D_80150008[];
extern s8 D_80150010[];
extern s8 D_80150018[];
extern s8 D_80150020[];
extern s8 D_8015002C[];
extern s8 D_80150038[];
extern s8 D_80150040[];
extern s8 D_801500A4[];
extern s8 D_801500AC[];

/* func_80135534_ovl3 - name: openControllerMenu(freeTexts)
 *
 * Sets up the menu D_8015A1D8 (text 0x2101): with its cursor on 0 calls func_80135180_ovl3(0) and hides the 8 entries
 * below; otherwise calls func_80135180_ovl3(1), fills them from a list chosen by the rule flags and the game mode
 * (func_8012DE88_ovl3) and calls func_8012DD2C_ovl3(0x19, 0).
 * With freeTexts it frees the drawn texts of the four entrants (func_8010AE4C_ovl3, textFree func_8000A358 with flags
 * 0x8030).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   menu        one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *               the cursor is on, +0x14 the address of its entries.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - func_8010AE4C_ovl3 is defined void and leaves the text's address in v0, where this function reads it.
 *     func_8000A358 takes the text's address as an integer.
 */
void func_80135534_ovl3(s32 arg0) {
    Menu *m = &D_8015A1D8;
    Part *p;
    s8 *tab;
    s32 i;

    m->unk14->unk60 = 0x2101;
    if (m->unk4 == 0) {
        func_80135180_ovl3(0);
        p = &m->unk14[1];
        for (i = 0; i < 8; i++, p++) {
            p->unk4A |= 1;
        }
    } else {
        func_80135180_ovl3(1);
        if ((D_800A9478.unk104 & 0x80000) && D_800A9478.unk112 == 2) {
            tab = (D_800A9478.unk104 & 2) ? D_801500AC : D_801500A4;
        } else {
            switch (func_801091F0_ovl3()) {
            case 2:
            case 3:
                if (D_800A9478.unk104 & 0x80) {
                    if (D_800A9478.unk104 & 1) {
                        tab = D_80150008;
                    } else {
                        tab = (D_800A9478.unk104 & 4) ? D_80150010 : D_80150018;
                    }
                } else if (D_800A9478.unk104 & 0x200) {
                    tab = D_8015002C;
                } else if (D_800A9478.unk104 & 4) {
                    tab = D_8014FFF8;
                } else if (D_800A9478.unk104 & 2) {
                    tab = D_80150020;
                } else {
                    tab = (D_800A9478.unk104 & 8) ? D_80150000 : D_8014FFF0;
                }
                break;
            default:
                tab = (D_800A9478.unk104 & 2) ? D_80150040 : D_80150038;
                break;
            }
        }
        func_8012DE88_ovl3(&m->unk14[1], tab, 8);
        func_8012DD2C_ovl3(0x19, 0);
    }
    if (arg0 != 0) {
        for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
            /* PC: the text's address is a pointer; menu_key_text gives it as the integer func_8000A358 takes. */
            u8 *text = func_8010AE4C_ovl3(i);
            func_8000A358(menu_key_text(text), 0x8030);
#else
            func_8000A358(func_8010AE4C_ovl3(i), 0x8030);
#endif
        }
    }
}
