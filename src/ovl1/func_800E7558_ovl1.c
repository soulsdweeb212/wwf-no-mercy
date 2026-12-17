#include "common.h"

/* 1 off: the ROM adds 1 to unk2 (addiu v1), this adds it to D[0]*2 (addiu v0) */
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk800F8808;

extern u16 *D_800F8808;
extern u8 *D_8010644C;

/* func_800E7558_ovl1 - name: moveAt(id, index)
 *
 * The other way of findMove (func_800E74B8_ovl1): move number index among slot id's moves, or 0 past the last.
 */
#ifdef TARGET_PC
/* PC: the same steps; group g's entry of the u16 table D_800F8808 is its number g * 2 (see func_800E74B8_ovl1),
 * where the N64 text adds g * 4 bytes to the table's address in an s32. */
u16 func_800E7558_ovl1(s32 id, s32 index) {
    s32 j;
    s32 n;
    s32 group;
    Unk800F8808 *e;
    u16 *p;

    for (j = 0; j < 4; j++) {
        group = D_8010644C[id * 4 + j];
        e = (Unk800F8808 *)&D_800F8808[group * 2];
        if (index < e->unk4) {
            break;
        }
        index -= e->unk4;
    }
    if (j < 4) {
        n = 1;
        p = &D_800F8808[D_800F8808[0] * 2 + (e->unk2 + n)];
        return p[index];
    }
    return 0;
}
#else
u16 func_800E7558_ovl1(s32 arg0, s32 arg1) {
    s32 j;
    s32 n;
    Unk800F8808 *e;
    u16 *p;

    for (j = 0; j < 4; j++) {
        e = (Unk800F8808 *)(D_8010644C[arg0 * 4 + j] * 4 + (s32)D_800F8808);
        if (arg1 < e->unk4) {
            break;
        }
        arg1 -= e->unk4;
    }
    if (j < 4) {
        n = 1;
        p = &D_800F8808[D_800F8808[0] * 2 + (e->unk2 + n)];
        return p[arg1];
    }
    return 0;
}
#endif
