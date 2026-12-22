#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries, the entries' definitions and their looks (the rows of D_8014BA98) are
 * port_decls.h's MenuScreen, MenuEntry, MenuEntryDef and MenuEntryStyle, whose fields have the names of this file's
 * views. This file only stores into unk5A, so MenuEntry's s16 gives the N64's bytes. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
typedef MenuEntryStyle Sub;
/* PC: D_80159338 is no variable of its own: it is screen 13 of D_80158360; port_decls.h declares D_8014BA98. */
#define D_80159338 (D_80158360[13])
extern u16 D_8014FF10[][6][2];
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
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
} Sub;

extern Menu D_80159338;
extern u16 D_8014FF10[][6][2];
extern Sub D_8014BA98[];
#endif

void func_8013C30C_ovl3(s32 arg0) {
    Menu *m = &D_80159338;
    Part *p = m->unk14;
    u16 (*src)[2] = D_8014FF10[arg0];
    s32 i;

    for (i = 0; i < 6; i++, p++, src++) {
        if (src[0][0] != 0) {
            p->unk4A &= 0xFFF0;
            p->unk60 = src[0][0];
            p->unk5A = src[0][1];
            if ((i < 4) & (arg0 == 2)) {
                p->unk40 = i * 0x34 - 0x4E;
                p->unk68 = &D_8014BA98[0x49];
            } else {
                p->unk40 = p->unk64->unk0;
                p->unk68 = &D_8014BA98[p->unk64->unkE];
            }
        } else {
            p->unk4A |= 1;
        }
    }
}
