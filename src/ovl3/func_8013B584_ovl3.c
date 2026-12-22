#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. D_801590DC is no variable of its own: it is the entries
 * (+0x14) of screen 11 of D_80158360. This file only stores into unk5A, so MenuEntry's s16 gives the N64's bytes. */
typedef MenuEntry Part;
#define D_801590DC (D_80158360[11].unk14)
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0xE];
    u16 unk5A;
    u8 pad5C[4];
    u16 unk60;
    u8 pad62[0x26];
} Part;

extern Part *D_801590DC;
#endif
extern u16 D_8014FEF8[][2];

void func_8013B584_ovl3(s32 arg0) {
    s32 i;
    u16 (*q)[2];
    Part *p;

    for (i = 0, p = &D_801590DC[8], q = &D_8014FEF8[arg0 * 2]; i < 4; q++, i += 2, p++) {
        if ((*q)[0] != 0) {
            p->unk4A &= 0xFFF0;
            p->unk60 = (*q)[0];
            p->unk5A = (*q)[1];
        } else {
            p->unk4A |= 1;
        }
    }
}
