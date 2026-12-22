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
    u8 pad4D;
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

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern u8 D_8014FA0C[][6];
extern s32 D_800F2954;
#ifdef TARGET_PC
/* PC: D_80158155 is byte 1 of D_80158154 (s8 [6], port_decls.h; a name inside another object). */
#define D_80158155 (D_80158154[1])
#else
extern s8 D_80158155;
#endif
extern s8 *D_8015B928;

s32 func_8010BE34_ovl3(Menu *, s32);

void func_8012DD2C_ovl3(s32 arg0, s32 arg1) {
    Menu *m = &D_80158360[arg0];
    Part *p;
    s32 btn;
    s32 n;
    s32 i;

    if (arg0 == 6) {
        p = m->unk14;
        btn = 0x400;
    } else {
        p = &m->unk14[1];
        btn = 0x100;
    }
    n = 8;
    for (i = 0; i < n; i++, p++) {
        if (p->unk60 != 0xFFFF) {
            if (D_8014FA0C[p->unk60 & 0xFF][0] > D_800F2954) {
                p->unk4A |= 8;
            } else {
                p->unk4A &= 0xFFF7;
            }
        }
    }
    if (m->unk14[m->unk4].unk4A & 0xF) {
        m->unk4 = func_8010BE34_ovl3(m, btn);
    }
    if (arg1 != 0) {
        if (D_80158155 >= 0 && D_80158155 >= m->unk4) {
            m->unk4 = D_80158155;
        } else if (*D_8015B928 >= 0 && *D_8015B928 >= m->unk4) {
            m->unk4 = *D_8015B928;
        }
    }
}
