#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the box's points are MenuPoints;
 * an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Obj;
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

typedef struct {
    u8 pad0[0x54];
    s16 unk54;
    u8 pad56[0xB];
    u8 unk61;
    u8 pad62[6];
    Sub *unk68;
} Obj;
#endif

typedef struct {
    s8 unk0[4];
} Team;

#ifdef TARGET_PC
/* PC: the N64 reads the bytes at D_800F612C + index * 4 themselves (lb and lhu at %lo(D_800F612C), with no lw of the
 * pointer first): for index 0 to 4 the four bytes of overlay 1's pointers D_800F612C to D_800F613C, for 5 the first
 * four of the bytes D_800F6140. Screen 14's entries with the codes 0x7B00 to 0x7B05 come here (func_80106B14_ovl3) with
 * index 0 to 5, the code's low byte (inferred). A NULL pointer is 0 on both machines; the N64 address that a pointer
 * holds otherwise has no PC counterpart, so the PC stops there. ovl1_save_word gives the N64's big-endian word. */
extern void *D_800F612C;
extern void *D_800F6130;
extern void *D_800F6134;
extern void *D_800F6138;
extern void *D_800F613C;
extern u8 D_800F6140[];

static u32 ovl1_save_word(s32 index) {
    void *pointer;

    switch (index) {
    case 0:
        pointer = D_800F612C;
        break;
    case 1:
        pointer = D_800F6130;
        break;
    case 2:
        pointer = D_800F6134;
        break;
    case 3:
        pointer = D_800F6138;
        break;
    case 4:
        pointer = D_800F613C;
        break;
    case 5:
        return ((u32)D_800F6140[0] << 24) | ((u32)D_800F6140[1] << 16) | ((u32)D_800F6140[2] << 8) | D_800F6140[3];
    default:
        port_fatal("func_80120C00_ovl3: the N64 reads the word at 0x800F612C + %d * 4, which the PC does not have",
                   index);
    }
    if (pointer != NULL) {
        port_fatal("func_80120C00_ovl3: the N64 reads overlay 1's pointer at 0x800F612C + %d * 4 as data",
                   index);
    }
    return 0;
}
#else
extern Team D_800F612C[];
#endif
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
void func_8012096C_ovl3(Gfx **, s32, Range *, Range *);

/* func_80120C00_ovl3 - name: drawBeltPart(gfx, part)
 *
 * Draws a part's belt (inferred): picture 0x50 (0x4F when byte 3 of D_800F612C's row +0x61 is negative) in the
 * part's second pair of points grown by its frame, and the belt's pictures (func_8012096C_ovl3).
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_80120C00_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Pos *pos;
    s32 n;
    s32 tex;

    g = *arg0;
    pos = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    x.min = pos[2].x;
    y.min = pos[2].y;
    x.max = pos[3].x;
    y.max = pos[3].y;
    func_800DAC40_ovl1(arg1->unk54, &x, &y);
#ifdef TARGET_PC
    /* PC: the N64 reads the byte +0x61, the low byte of the u16 at +0x60 */
    n = arg1->unk60 & 0xFF;
#else
    n = arg1->unk61;
#endif
    tex = 0x50;
#ifdef TARGET_PC
    /* PC: the N64's byte at D_800F612C + n * 4 + 3, the low byte of ovl1_save_word(n), as above. */
    if ((s8)(ovl1_save_word(n) & 0xFF) < 0) {
#else
    if (D_800F612C[n].unk0[3] < 0) {
#endif
        tex = 0x4F;
    }
    func_80122D88_ovl3(&g, tex, &x, &y);
    x.min = pos[2].x;
    y.min = pos[2].y;
    x.max = pos[3].x;
    y.max = pos[3].y;
    func_8012096C_ovl3(&g, n, &x, &y);
    *arg0 = g;
}
