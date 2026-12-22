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

typedef struct {
    s32 unk0;
    u8 unk4[4];
} Cfg;

extern Cfg D_8009ED20;
extern s32 D_8015B80C;
#ifdef TARGET_PC
/* PC: D_8015B1C4, D_80158D34 are places inside the screens D_80158360 (port_decls.h). */
#define D_8015B1C4 (D_80158360[38].unk14)
#define D_80158D34 (D_80158360[8].unk14)
#else
extern Part *D_8015B1C4;
extern Part *D_80158D34;
#endif

s32 func_8012E670_ovl3(s32 arg0) {
    s32 i;

    D_8015B80C = 0;
    if (arg0 < 0) {
        D_8015B1C4[9].unk62 = 2;
        for (i = 0; i < 4; i++) {
            D_8009ED20.unk4[i] = D_80158D34[i].unk4C;
        }
    } else if ((D_800A9478.unk104 & 0x60000) || D_800A9478.unk114 == 4) {
        if (D_800A9478.unk104 & 0x40000) {
            D_800A9478.unk10A = D_800A9478.unk114;
        } else {
            D_800A9478.unk10A = 4;
        }
        D_8009ED20.unk4[0] = 0;
        D_8009ED20.unk4[1] = 0;
        D_8009ED20.unk4[2] = 0;
        D_8009ED20.unk4[3] = 0;
    } else {
        D_800A9478.unk10A = D_800A9478.unk114;
        D_8009ED20.unk4[0] = D_800A9478.unk114 / 4;
        D_8009ED20.unk4[1] = D_800A9478.unk114 / 4;
        D_8009ED20.unk4[2] = D_800A9478.unk114 / 4;
        D_8009ED20.unk4[3] = D_800A9478.unk114 / 4;
    }
    return 0x1A;
}
