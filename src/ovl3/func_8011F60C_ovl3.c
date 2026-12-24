#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the box's points are MenuPoints;
 * an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u8 pad4A[0xA];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[0x10];
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74[2];
    u8 pad78[2];
    s16 unk7A;
} Obj;
#endif

typedef struct {
    u8 pad0[0x108];
    s16 unk108;
} Game;

extern u16 D_8015B8A0[];
extern Game D_800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 */
s32 func_800E06D8_ovl1(Gfx **, s32);
#endif
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
void func_8011ECC0_ovl3(Gfx **, s32, Range *, Range *);
void func_8011F4AC_ovl3(Gfx **, Obj *, s32, s32, s32, s32);

/* func_8011F60C_ovl3 - name: drawNameGrid(gfx, part, flags)
 *
 * With flag 0x80, draws a grid of names (func_8011F4AC_ovl3) in two columns of +0x74[0] and +0x74[1] rows from
 * D_8015B8A0, spreading as +0x48 runs to 0x7F, and a frame (func_8011ECC0_ovl3) round the chosen one (+0x7A) once
 * spread; otherwise two pictures (0x45AD, 0x45AC) and the name flags & 0x1F.
 */
void func_8011F60C_ovl3(Gfx **arg0, Obj *arg1, s32 arg2) {
    Range x;
    Range y;
    Gfx *g;
    Pos *pos;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 dx;
    s32 dy;

    g = *arg0;
    pos = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg2 & 0x80) {
        n = arg1->unk48;
        if (n <= 0) {
            n += 0x7F;
        }
        k = 0;
        for (i = 0; i < 2; i++) {
#ifdef TARGET_PC
            /* PC: the two counts at +0x74 are MenuEntry's pair74 */
            for (j = 0; j < arg1->pair74[i]; j++, k++) {
                if (i * arg1->pair74[0] + j != arg1->unk7A) {
#else
            for (j = 0; j < arg1->unk74[i]; j++, k++) {
                if (i * arg1->unk74[0] + j != arg1->unk7A) {
#endif
                    func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
                    func_800E06D8_ovl1(&g, 0x53);
                    func_8011F4AC_ovl3(&g, arg1, 0, D_8015B8A0[k], i * (n * 131.6) * (1.0 / 127), j * (n * 16.0) * (1.0 / 127));
                }
            }
        }
        k = D_8015B8A0[arg1->unk7A];
#ifdef TARGET_PC
        /* PC: as above */
        dx = (arg1->unk7A / arg1->pair74[0]) * (n * 131.6) * (1.0 / 127);
        dy = (arg1->unk7A % arg1->pair74[0]) * (n * 16.0) * (1.0 / 127);
#else
        dx = (arg1->unk7A / arg1->unk74[0]) * (n * 131.6) * (1.0 / 127);
        dy = (arg1->unk7A % arg1->unk74[0]) * (n * 16.0) * (1.0 / 127);
#endif
        if (arg1->unk48 == 0) {
            x.min = pos[1].x + dx;
            x.max = pos[2].x + dx;
            y.min = pos[2].y + dy;
            y.max = pos[1].y + dy;
            func_8011ECC0_ovl3(&g, arg1->unk54, &x, &y);
        }
    } else {
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
        if (func_800E06D8_ovl1(&g, 0x45AD) != 0) {
            x.min = pos[0].x;
            y.min = pos[0].y;
            x.max = pos[1].x;
            y.max = pos[1].y;
            func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x10, 0x10);
        }
        if (func_800E06D8_ovl1(&g, 0x45AC) != 0) {
            x.min = pos[2].x;
            y.min = pos[2].y;
            x.max = pos[3].x;
            y.max = pos[3].y;
            func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x10, 0x10);
        }
        dx = dy = 0;
        k = arg2 & 0x1F;
    }
    func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
    func_8011F4AC_ovl3(&g, arg1, arg1->unk54, k, dx, dy);
    *arg0 = g;
}
