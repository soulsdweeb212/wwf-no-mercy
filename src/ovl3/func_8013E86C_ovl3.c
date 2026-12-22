#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x74];
    s16 unk74;
    u8 pad76[0x88 - 0x76];
} Part;
#endif

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 unkC;
} Cur;

#ifdef TARGET_PC
/* PC: D_8015A804 and D_8015A7FA are no variables of their own: the entries (+0x14) and +0xA of screen 30 of
 * D_80158360. */
#define D_8015A804 (D_80158360[30].unk14)
#define D_8015A7FA (D_80158360[30].unkA)
#else
extern Part *D_8015A804;
extern u16 D_8015A7FA;
#endif
extern Cur D_801582A0;

void func_8013E86C_ovl3(s32 arg0) {
    Part *p = D_8015A804;
    s32 day;

    if (D_8015A7FA == 1 && D_801582A0.unkC == 2 && D_801582A0.row < 6) {
        day = D_801582A0.row * 7 + 1;
        if (p[8].unk74 < D_801582A0.col + day) {
            if (arg0 < 0) {
                D_801582A0.col = (p[8].unk74 - 1) % 7;
            } else {
                D_801582A0.col = 0;
            }
        }
    }
}
