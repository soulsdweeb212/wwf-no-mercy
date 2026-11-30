#include "common.h"

typedef struct {
    s32 unk0[4];
} S80003BD0;

typedef struct {
    u16 *unk0;
    u16 *unk4;
} Out;

void func_80003BD0(S80003BD0 *, u16);
void func_80003C94(S80003BD0 *, u16, void *);
extern u16 *D_8016CBB8[];

/* Loads texture file arg1 into buffer arg2 (0x10-byte header, palette, pixels); returns 1 unless it has 16 colours. */
s32 func_80140730_ovl5(Out *arg0, u16 arg1, s32 arg2) {
    S80003BD0 sp10;
    S80003BD0 sp20;
    u16 *p;
    u16 *q;

    func_80003BD0(&sp10, arg1);
    func_80003C94(&sp20, arg1, D_8016CBB8[arg2]);
    q = D_8016CBB8[arg2];
    p = q;
    q += 8;
    arg0->unk4 = q;
    q += p[5];
    arg0->unk0 = q;
    return p[5] != 0x10;
}
