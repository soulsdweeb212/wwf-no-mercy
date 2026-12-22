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
    u8 pad52[4];
    u8 unk56;
    u8 pad57[9];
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
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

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
    s16 unk116;
    s16 unk118;
    u8 pad11A[0xE];
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

extern Game D_800A9478;

typedef struct {
    s32 unk0;
    u8 unk4[4];
} Cfg;

extern Cfg D_8009ED20;
#ifdef TARGET_PC
/* PC: D_80158D20, D_8015B1B0 are places inside the screens D_80158360 (port_decls.h). */
#define D_80158D20 (D_80158360[8])
#define D_8015B1B0 (D_80158360[38])
#else
extern Menu D_80158D20;
extern Menu D_8015B1B0;
#endif

s32 func_8012E2F4_ovl3(s32 arg0) {
    Menu *m = &D_80158D20;
    Part *p = m->unk14;
    s32 x = 0;
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 4; i++, p++) {
        p->unk4C = D_8009ED20.unk4[i];
        if (arg0 != 0) {
            p->unk60 = i + 0x6A01;
            p->unk44 = x - 0x2A;
            p->unk4A |= 8;
            x += (D_8009ED20.unk4[i] + 4) / 5 * 12 + 6;
        } else {
            p->unk60 = i + 0x6A81;
            p->unk44 = p->unk64->unk2;
            p->unk4A &= 0xFFF7;
        }
        p->unk62 = sum + ((D_800A9478.unk114 - 3) << 8);
        sum += p->unk4C;
    }
    m->unk14[5].unk4A &= 0xFFFB;
    if (arg0 != 0) {
        p->unk4A |= 1;
        p++;
        p->unk40 = -p->unk64->unk0;
        m->unkA = 1;
        D_80158D20.unk4 = 5;
        D_8015B1B0.unk14[9].unk62 = 1;
        D_8015B1B0.unk14[9].unk60 = 0x82FF;
    } else {
        p->unk60 = 0x6A80;
        p->unk4C = 0;
        p->unk4A &= 0xFFF0;
        p->unk62 = (D_800A9478.unk114 - 4) << 8;
        p++;
        p->unk40 = p->unk64->unk0;
        m->unkA = 0;
        D_80158D20.unk4 = 0;
    }
    return 8;
}
