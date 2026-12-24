#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x68];
    Sub *unk68;
} Part;
#endif

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2[4];
    u16 unk6;
} Spark;

extern Spark D_8015B7D0[];

void func_8011CB64_ovl3(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_801232A4_ovl3 - name: drawSparks(gfx, part, index)
 *
 * Draws the four short lines that fly out from the sides of the part's box while spark index of D_8015B7D0 runs
 * (inferred: its +0 counts the frames up from 1, its +2 holds four lengths, its +6 flags pick the directions), each a
 * rectangle through func_8011CB64_ovl3 that fades by 16 a frame.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_801232A4_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Gfx *g;
    Pos *p;
    Spark *q;
    s32 i;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 c;
    s32 d;
    s8 n;

    g = *arg0;
    q = &D_8015B7D0[arg2];
    p = arg1->unk68->unk4;
    n = q->unk0;
    if (n > 0) {
        for (i = 0; i < 4; i++) {
            if (i & 1) {
                if (i & 2) {
                    x0 = p[0].x - 1;
                    x1 = p[0].x;
                } else {
                    x0 = p[1].x;
                    x1 = p[1].x + 1;
                }
                if (q->unk6 & 0x800) {
                    y0 = 0;
                    y1 = q->unk2[i] * 3 / 10 * n;
                } else if (q->unk6 & 0x400) {
                    y1 = 0;
                    y0 = -(q->unk2[i] * 3 / 10 * n);
                } else {
                    d = q->unk2[i] * 3 / 10 * (n / 2);
                    y0 = -d;
                    y1 = d;
                }
            } else {
                if (i & 2) {
                    y0 = p[1].y;
                    y1 = p[1].y + 1;
                } else {
                    y0 = p[0].y - 1;
                    y1 = p[0].y;
                }
                if (q->unk6 & 0x200) {
                    x0 = 0;
                    x1 = q->unk2[i] * 7 / 10 * n;
                } else if (q->unk6 & 0x100) {
                    x1 = 0;
                    x0 = -(q->unk2[i] * 7 / 10 * n);
                } else {
                    d = q->unk2[i] * 7 / 10 * (n / 2);
                    x0 = -d;
                    x1 = d;
                }
            }
            c = 0xFF - (q->unk0 - 1) * 16;
            if (c > 0xFF) {
                c = 0xFF;
            }
            if (c < 0) {
                c = 0;
            }
            func_8011CB64_ovl3(&g, x0, y0, x1, y1, 0x3F, 0xFF, 0x3F, c, 0);
        }
        q->unk0++;
    }
    *arg0 = g;
}
