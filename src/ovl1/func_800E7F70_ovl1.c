#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F6600 (WrestlerGroup, the same fields) */
typedef struct {
    u16 unk0;
    u16 unk2;
    u8 *unk4;
} Unk800F6600;

extern Unk800F6600 D_800F6600[];
#endif
extern u8 *D_80105B64;
extern s32 D_80106430;
extern u8 *D_8010644C;

s32 func_800E7F70_ovl1(s32 arg0) {
    s32 pad[1];
    s32 i;
    u8 *p;
    u8 *q;
    u8 c;

    D_80106430 = 0;
    q = D_800F6600[arg0].unk4;
    for (i = 0; i < D_800F6600[arg0].unk2; i++) {
        c = q[i];
        if (D_8010644C[c * 4] != 0) {
            D_80105B64[D_80106430] = c;
            D_80106430++;
        }
    }
    return D_80106430;
}
