#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and their entries are port_decls.h's MenuScreen and MenuEntry, whose fields have the names of
 * this file's views. This file only stores into unk62. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    s16 unk62;
    u8 pad64[0x10];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    u8 pad7A[0xE];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
} Menu;
#endif

s32 func_800E7180_ovl1(s32);
extern s8 D_80105A00[];
#ifdef TARGET_PC
/* PC: D_8015AB98 is no variable of its own: it is screen 33 of D_80158360. */
#define D_8015AB98 (D_80158360[33])
#else
extern Menu D_8015AB98;
#endif

s32 func_80141F34_ovl3(void) {
    Menu *menu = &D_8015AB98;
    s32 ret = 0;
    s32 i;
    s32 j;
    Part *p;

    for (i = 0; i < 0x15; i++) {
        if (func_800E7180_ovl1(i) <= D_80105A00[i]) {
            D_80105A00[i] = 0;
            p = menu->unk14;
            for (j = 0; j < 8; j++, p++) {
                if (p->unk60 == 0xFFFF) {
                    break;
                }
                if ((p->unk60 & 0xFF) == i) {
                    p->unk62 = p->unk76 = p->unk78 = 0;
                    break;
                }
            }
            ret = 1;
        }
    }
    return ret;
}
