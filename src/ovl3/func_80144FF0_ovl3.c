#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. D_8015B1C4 is no variable of its own: it is the entries
 * (+0x14) of screen 38 of D_80158360. */
typedef MenuEntry Part;
#define D_8015B1C4 (D_80158360[38].unk14)
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0xA];
    u8 unk56;
    u8 pad57[0x31];
} Part;

extern Part *D_8015B1C4;
#endif

void func_80144FF0_ovl3(void) {
    Part **list = &D_8015B1C4;
    Part *p;
    s32 i;

    p = *list;
    p[16].unk56 = 0;
    for (i = 0, p = *list; i < 16; i++, p++) {
        p->unk4A |= 2;
    }
}
