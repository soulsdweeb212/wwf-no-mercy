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

typedef struct {
    u8 pad0[0x2D];
    u8 unk2D;
    u8 pad2E[8];
} Career;

typedef struct {
    u8 pad0[0x38];
    s8 unk38;
} Save;

#ifdef TARGET_PC
/* PC: D_80158E6C is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158E6C (D_80158360[9].unk14)
#else
extern Part *D_80158E6C;
#endif
#ifdef TARGET_PC
/* PC: D_80158159 is byte 5 of D_80158154 (s8 [6], port_decls.h; a name inside another object). */
#define D_80158159 (D_80158154[5])
#else
extern s8 D_80158159;
#endif
extern s32 D_8015B80C;
extern Career D_80158170[];
extern Save D_800AA050;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_8012E670_ovl3(s32);

s32 func_8012E9F0_ovl3(void) {
    Part *p = D_80158E6C;
    s32 r = 9;
    s8 n;
    s16 k;

    if (D_800A9478.unk104 & 0x200) {
        n = p->unk4E;
        D_800A9478.unk114 = n * 4;
        k = D_800A9478.unk114;
        if (k < 4) {
            D_800A9478.unk114 = 4;
        } else if (k > 0x28) {
            D_800A9478.unk114 = 0x28;
        }
        D_80158159 = D_800A9478.unk114;
        r = func_8012E670_ovl3(1);
    } else if (func_801091F0_ovl3() == 2) {
        D_80158170[D_800AA050.unk38].unk2D = p->unk4E + 1;
    } else {
        n = p->unk4E;
        D_800A9478.unk116 = 0;
        D_800A9478.unk118 = 0;
        D_800A9478.unk112 = n + 1;
        D_80158159 = D_800A9478.unk112;
        if (D_800A9478.unk104 & 2) {
            D_800A9478.unk10A = D_800A9478.unk112 * 2;
        } else {
            D_800A9478.unk10A = D_800A9478.unk112;
        }
        D_8015B80C = 0;
        r = 0x1A;
    }
    return r;
}
