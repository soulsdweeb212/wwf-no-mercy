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
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x88 - 0x4C];
} Part;

extern Part *D_8015A804;
#endif
extern struct {
    s32 col;
    s32 row;
} D_801582A0;

void func_8013F0F0_ovl3(s32 arg0) {
    if (!(D_8015A804[D_801582A0.row].unk4A & 0xF)) {
        if (arg0 != 0) {
            D_801582A0.col = 15;
            if (D_801582A0.row == 5) {
                D_801582A0.row = 4;
            } else {
                D_801582A0.row = 5;
            }
        } else if (D_801582A0.col < 5) {
            D_801582A0.col = 15;
            D_801582A0.row = 4;
        } else if (D_801582A0.col < 10) {
            D_801582A0.col = 15;
            D_801582A0.row = 5;
        } else {
            D_801582A0.row = 5;
        }
    }
}
