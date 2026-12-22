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
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
} ItemDef;

typedef struct {
    u8 pad0[0x44];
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
#endif

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Item;

typedef struct {
    Item unk0[6];
    u16 unk30;
    u16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

extern S800A3E48 D_800A3E48;
#ifdef TARGET_PC
/* PC: D_80159338 is no variable of its own: it is screen 13 of D_80158360. */
#define D_80159338 (D_80158360[13])
#else
extern Menu D_80159338;
#endif
void bcopy(void *, void *, s32);

void func_8013CC3C_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    Menu *m = &D_80159338;
    Src *a = &D_800A3E48.unk68[arg0];
    Src *b = &D_800A3E48.unk68[arg1];
    Src tmp;

    if (arg2 == 0x632) {
        bcopy(a, &tmp, 0x34);
        bcopy(b, a, 0x34);
        bcopy(&tmp, b, 0x34);
        m->unkA |= (arg0 >= 7) ? 0x20 : 0x40;
    } else {
        bcopy(a, b, 0x34);
    }
    m->unkA |= (arg1 >= 7) ? 0x20 : 0x40;
}
