#include "common.h"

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

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[0x12];
    s16 unk74;
    u8 pad76[0x12];
} Part;

extern Game D_800A9478;
extern Part *D_80158E6C;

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
