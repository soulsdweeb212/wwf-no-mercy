#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Save;

u8 *func_80008184(s32, s32);
u8 *func_8000A888(s32, s32);
void func_801171AC_ovl3(u8 *, u16 *, u8 *, u8 *);
extern s32 D_8004597C;
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern Save D_800A9478;
extern u8 D_801488B8[];

u8 *func_80117230_ovl3(u16 *ids) {
    u8 *p = func_80008184((ids[0] + ids[1]) << 16, 0x1B);
    u8 *name;
    u8 *name2;

    if (p == NULL) {
        return D_801488B8;
    }
    name = func_8000A888(D_800A4038[D_8004597C], D_800A8958[D_8004597C]);
    if (D_800A9478.unk104 & 2) {
        name2 = func_8000A888(D_800A4038[D_8004597C + 1], D_800A8958[D_8004597C + 1]);
    } else {
        name2 = NULL;
    }
    if (*p == 0xFF) {
        func_801171AC_ovl3(p, ids, name, name2);
    }
    return p;
}
