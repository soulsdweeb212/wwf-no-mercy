#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. D_8015A804 is no variable of its own: it is the entries
 * (+0x14) of screen 30 of D_80158360. */
typedef MenuEntry Part;
#define D_8015A804 (D_80158360[30].unk14)
#else
typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;

extern Part *D_8015A804;
#endif
#ifdef TARGET_PC
/* PC: D_801582A4 is no variable of its own: it is the row (+0x4) of the menus' cursor D_801582A0 (four s32), which is
 * declared whole so that the row lies inside the declared object (the sanitizers check that); its column is word 0. */
extern s32 D_801582A0[4];
#define D_801582A4 D_801582A0[1]
#else
extern s32 D_801582A0;
extern s32 D_801582A4;
#endif
u8 *func_80113814_ovl3(s32, s32);

u8 *func_8013E47C_ovl3(void) {
    Part *p = &D_8015A804[8];
    u8 *r = func_80113814_ovl3(p->unk60, p->unk62);
    s32 n;

    if (r == NULL) {
        return NULL;
    }
#ifdef TARGET_PC
    /* PC: the column is word 0 of the cursor, as above (also in the two tests below). */
    s32 column = D_801582A0[0];
    n = column + (D_801582A4 << 6);
#else
    n = D_801582A0 + (D_801582A4 << 6);
#endif
    if (p->unk60 & 0x80) {
        n += 6;
    } else {
#ifdef TARGET_PC
        if (column >= 5) {
            n += 2;
        }
        if (column >= 10) {
            n += 2;
        }
#else
        if (D_801582A0 >= 5) {
            n += 2;
        }
        if (D_801582A0 >= 10) {
            n += 2;
        }
#endif
    }
    return r + n;
}
