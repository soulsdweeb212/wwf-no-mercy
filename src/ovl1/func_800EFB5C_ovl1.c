#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
#ifdef TARGET_PC
    /* PC: the text's address, as wide as a pointer (TextSlot's text). */
    uptr unk0;
#else
    s32 unk0;
#endif
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    u16 unk14;
} Line;

#ifdef TARGET_PC
/* PC: Line is this file's view of a TextSlot (port_decls.h), and its fields lie where TextSlot's do. func_80009934
 * takes the text's address and returns the width of its first characters, as its PC definition does (port_decls.h
 * cannot declare it while files of overlay 3 declare it with other types); the N64 reads that result as a u16 (andi
 * 0xFFFF after the jal). */
_Static_assert(offsetof(Line, unk4) == offsetof(TextSlot, image) && offsetof(Line, unkC) == offsetof(TextSlot, pitch) &&
                   offsetof(Line, unk12) == offsetof(TextSlot, flags) &&
                   offsetof(Line, unk14) == offsetof(TextSlot, length),
               "Line follows TextSlot");
u32 func_80009934(u8 *text, u16 flags, s32 count);
#else
u16 func_80009934(s32, u16, s32);
#endif
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);

/* func_800EFB5C_ovl1 - name: typeOutTextLines(gfx, lines, x, y, count, shown, centre)
 *
 * Draws count text lines (drawn text slots) one under another, 16 apart, showing only shown characters in all (the line
 * where they end cut by func_80009934); centre centres each line on the 480-pixel screen. Returns the characters of
 * all the lines.
 *
 * Worth knowing:
 *   - func_80009934 is defined void on the N64; the width read is what its last call left in v0.
 */
s32 func_800EFB5C_ovl1(Gfx **arg0, Line **arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;
    s32 n = 0;
    s32 i;
    s32 w;

    for (i = 0; i < arg4; i++, arg3 += 0x10) {
        if (arg5 >= n) {
            if (arg6 != 0) {
                arg2 = (0x1E0 - arg1[i]->unkC) / 2;
            }
            if (n + arg1[i]->unk14 < arg5) {
                w = arg1[i]->unkC;
            } else {
#ifdef TARGET_PC
                /* PC: as above. */
                u8 *text = (u8 *)arg1[i]->unk0;
                u16 width = func_80009934(text, arg1[i]->unk12, arg5 - n + 1);
                w = width;
#else
                w = func_80009934(arg1[i]->unk0, arg1[i]->unk12, arg5 - n + 1);
#endif
            }
            func_800DACD8_ovl1(&g, arg1[i]->unk4, 0, arg2, arg3, arg1[i]->unkC, arg1[i]->unkE, w, arg1[i]->unkE);
        }
        n += arg1[i]->unk14;
    }
    *arg0 = g;
    return n;
}
