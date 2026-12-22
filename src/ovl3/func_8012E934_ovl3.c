#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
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
} Game;

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[0x12];
    s16 unk74;
    u8 pad76[0x12];
} Part;
#endif

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: D_80158E6C is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158E6C (D_80158360[9].unk14)
#else
extern Part *D_80158E6C;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_8012E784_ovl3(Part *, s32);

s32 func_8012E934_ovl3(void) {
    Part *p = D_80158E6C;

    if (func_801091F0_ovl3() == 2) {
        func_8012E784_ovl3(p, 0);
    } else if (D_800A9478.unk104 & 0x200) {
        func_8012E784_ovl3(p, D_800A9478.unk114);
    } else {
        func_8012E784_ovl3(p, D_800A9478.unk112);
    }
    if (D_800A9478.unk104 & 0x200) {
        p[1].unk60 = 0x902;
    } else if (D_800A9478.unk104 & 2) {
        p[1].unk60 = 0x981;
    } else if (func_801091F0_ovl3() == 2) {
        p[1].unk60 = 0x900;
    } else {
        p[1].unk60 = 0x902;
    }
    p[0].unk74 = 0;
    p[1].unk74 = 0;
    return 9;
}
