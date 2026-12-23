#include "common.h"

typedef struct {
    s32 unk0[4];
} S80003BD0;

typedef struct {
    u16 *unk0;
    u16 *unk4;
} Out;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 and func_80003C94 */
void func_80003BD0(S80003BD0 *, u16);
void func_80003C94(S80003BD0 *, u16, void *);
#endif
extern u16 *D_8016CBB8[];

#ifdef TARGET_PC
/* PC: a whole version: the picture is port.h's SpritePair, and func_80003C94 returns the descriptor that the N64 C
 * has it write through a first parameter. */
s32 func_80140730_ovl5(SpritePair *picture, u16 file, s32 buffer) {
    ResDesc found;
    u16 *header;
    u16 *palette;
    u16 paletteCount;

    func_80003BD0(&found, file);
    func_80003C94(file, D_8016CBB8[buffer]);
    header = D_8016CBB8[buffer];
    palette = header + 8;
    picture->pal = palette;
    paletteCount = header[5];
    picture->tex = (u8 *)(palette + paletteCount);
    return paletteCount != 0x10;
}
#else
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
#endif
