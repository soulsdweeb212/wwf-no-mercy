#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; an entry's +0x68 is a row of
 * D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the
 * PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntryStyle Sub;
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    u8 pad14[4];
    s16 unk18;
    s16 unk1A;
} Box;

typedef struct {
    s32 unk0;
    Box *unk4;
} Sub;

typedef struct {
    u8 pad0[0x68];
    Sub *unk68;
} Obj;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8000A3B8(Gfx **);

/* func_80120D18_ovl3 - name: drawEmptyBox(gfx, part)
 *
 * Sets the colour combiner and the text modes (func_8000A3B8); reads the part's box but draws nothing.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
#ifdef TARGET_PC
/* PC: the entry's box is a list of MenuPoints; the N64 view's Box reads its +0x10 to +0x1A, points 2 and 3. */
void func_80120D18_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    MenuPoint *box;

    g = *arg0;
    box = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    x.min = box[2].x;
    y.min = box[2].y;
    x.max = box[3].x;
    y.max = box[3].y;
    func_8000A3B8(&g);
    *arg0 = g;
}
#else
void func_80120D18_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Box *b;

    g = *arg0;
    b = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    x.min = b->unk10;
    y.min = b->unk12;
    x.max = b->unk18;
    y.max = b->unk1A;
    func_8000A3B8(&g);
    *arg0 = g;
}
#endif
