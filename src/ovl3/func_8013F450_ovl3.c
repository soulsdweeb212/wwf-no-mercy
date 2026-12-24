#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, and the rows of D_80150AA0 its MenuChoiceRow (fields named as in this file's views). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
typedef MenuChoiceRow Row;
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

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xE];
} Row;
#endif

typedef struct {
    u8 pad0[8];
#ifdef TARGET_PC
    /* PC: the 12 option values, as in func_80133FE0_ovl3; the variable ends at D_80091CB4. The entries 0x8608 to
     * 0x8615 pick values 1 to 11 through D_80150CFC. */
    s8 unk8[12];
#else
    s8 unk8[8];
#endif
} S80091CA0;

#ifdef TARGET_PC
/* PC: D_80159CF8 is no variable of its own: it is screen 21 of D_80158360; port_decls.h declares D_80150AA0. */
#define D_80159CF8 (D_80158360[21])
extern s8 D_80158168;
/* PC: D_80150CFC is entry 8 of the table D_80150CF4 (14 numbers, which func_8012412C_ovl3 indexes from 0), the one
 * variable there (pc_rules 3.8). */
extern s8 D_80150CF4[];
#define D_80150CFC (&D_80150CF4[8])
#else
extern Menu D_80159CF8;
extern s8 D_80158168;
extern s8 D_80150CFC[];
extern Row D_80150AA0[];
#endif
extern S80091CA0 D_80091CA0;
#ifdef TARGET_PC
/* PC: D_8010663E and D_80106640 are no variables of their own: fields of overlay 1's PadRecord D_80106638 (D_8010663E
 * +0x06 and D_80106640 +0x08). */
#define D_8010663E (D_80106638.pressed)
#define D_80106640 (D_80106638.unk8)
#else
extern u16 D_8010663E;
extern u16 D_80106640;
#endif
extern s32 D_8015B9E0;

s32 func_8013F450_ovl3(void) {
    Menu *m = &D_80159CF8;
    Part *p;
    s32 ret = -1;
    s32 k;
    s32 buttons;
    Row *row;

    if (D_80158168 != 0) {
        p = &m->unk14[m->unk4];
        k = p->unk60 & 0xFF;
        row = &D_80150AA0[k];
        k = p->unk60 - 0x8608;
        k = D_80150CFC[k];
        buttons = D_8010663E | D_80106640;
        if (buttons & 0x200) {
            if (--D_80091CA0.unk8[k] < 0) {
                D_80091CA0.unk8[k] = row->unk4 - 1;
            }
            D_8015B9E0 = 0x405;
            ret = 0x15;
        } else if (buttons & 0x100) {
            if (++D_80091CA0.unk8[k] >= row->unk4) {
                D_80091CA0.unk8[k] = 0;
            }
            D_8015B9E0 = 0x405;
            ret = 0x15;
        }
    } else {
        D_8015B9E0 = -1;
    }
    return ret;
}
