#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and their entries are port_decls.h's MenuScreen and MenuEntry, whose fields have the names of
 * this file's views. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
/* PC: D_8015A580 is no variable of its own: it is screen 28 of D_80158360. */
#define D_8015A580 (D_80158360[28])
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x60 - 0x4C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x14 - 6];
    Part *unk14;
    u8 pad18[0x138 - 0x18];
} Menu;

extern Menu D_8015A580;
#endif
extern s32 D_8015B930[4][11];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (group 1's section: it returns an s8) */
s32 func_801091F0_ovl3(void);
#endif
void func_80138D10_ovl3(void);

s32 func_80140104_ovl3(s32 arg0) {
    Part *p = D_8015A580.unk14;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 11; j++) {
            D_8015B930[i][j] = 0;
        }
    }
    func_80138D10_ovl3();
    p[1].unk62 = 0;
    if (func_801091F0_ovl3() == 0) {
        if (arg0 != 0) {
            p[7].unk60 = 0x61B;
        } else {
            p[7].unk60 = 0x61C;
        }
        p[6].unk4A &= 0xFFF0;
    } else {
        p[7].unk60 = 0x61B;
        p[6].unk4A |= 1;
    }
    D_8015A580.unk4 = 5;
    return 0x1C;
}
