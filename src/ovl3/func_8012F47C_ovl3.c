#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u8 pad62[0x26];
} Part;
#endif

#ifdef TARGET_PC
/* PC: D_801596F4 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801596F4 (D_80158360[16].unk14)
#else
extern Part *D_801596F4;
#endif
extern u16 D_8014FF70[][2];

void func_8012F47C_ovl3(s32 arg0) {
    Part *p = &D_801596F4[16];
    u16 *q;
    s32 i;

    if (arg0 & 0x80) {
        p->unk4A &= 0xFFF7;
    } else {
        p->unk4A |= 8;
    }
    q = D_8014FF70[arg0 & 0x7F];
    p++;
    for (i = 0; i < 2; i++, p++, q++) {
        if (*q != 0) {
            p->unk4A &= 0xFFF0;
            p->unk60 = *q;
        } else {
            p->unk4A |= 1;
            p->unk60 = 0xFFFF;
        }
    }
}
