#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 pad0[0x10];
} Vtx;

typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} Rect;

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry and MenuScreen. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x20];
    Slot unk128[50];
} S800A9478;

typedef struct {
    u8 pad0[2];
    u8 unk2[2];
    u8 unk4[2];
    u8 pad6[0x2E];
} Rec;

typedef struct {
    u8 pad0[0x68];
    Rec unk68[1];
} S800A3E48;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

extern s16 D_800457A4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern S800A9478 D_800A9478;
extern S800AA050 D_800AA050;
extern S800A3E48 D_800A3E48;
extern s32 D_800BD948; /* D_800BD930 + 0x18 */
extern s32 D_80149FB4;
extern u16 D_80149FBC[];
extern u16 D_80149FC8[];
extern Rect D_8014A4E4[];

u8 *func_8000A888(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AB9C, func_8000AE38, func_800DCB14_ovl1 and func_801091F0_ovl3 */
s8 func_8000AB9C(s32, s32);
s32 func_8000AE38(s32);
void func_800DCB14_ovl1();
s32 func_801091F0_ovl3(void);
#endif
void func_80113DB4_ovl3(Gfx **, Vtx *, u16, s32, s32, s32, s32, s32, s32, u8);
void func_80114294_ovl3(Gfx **, u16, s32, s32, s32, s32, u8);

/* func_80114FBC_ovl3 - name: drawSlotBoxes(gfx, vtx, layout, count, boxes, pictures, names, marks)
 *
 * Draws count slots of the match (D_800A9478 +0x128): a box each, and for a slot with a wrestler his picture, a mark
 * when he is the current record's (D_800A3E48), and his name (func_8000A888); an empty slot shows its number or side
 * mark, and the slot being chosen (D_800BD948) the selected entry's wrestler with a pulsing frame. layout 0 or more
 * adds its box D_8014A4E4[layout] and the pictures of that layout (0x45AE, 0x45AF, 0x45B0).
 *
 * Terms:
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 */
void func_80114FBC_ovl3(Gfx **arg0, Vtx *arg1, s8 arg2, s8 arg3, Rect *arg4, Rect *arg5, Rect *arg6, Rect *arg7) {
    Gfx *g = *arg0;
    Menu *m = &D_80158360[D_800457A4];
    Part *part = &m->unk14[m->unk4];
    Rect *r = arg4;
    Rect *q;
    s32 i;
    s32 n;

    for (i = 0; i < arg3; i++) {
        if (arg2 > 4 && i == 0) {
            func_80113DB4_ovl3(&g, arg1, 0x459A, 3, r->x0, r->y0, r->x1, r->y1, 6, 0x80);
        } else {
            func_80113DB4_ovl3(&g, arg1, 0x459A, 3, r->x0, r->y0, r->x1, r->y1, 2, 0x80);
        }
        r++;
        arg1 += 4;
    }
    r = arg5;
    q = arg6;
    for (i = 0; i < arg3; i++) {
        s16 id = D_800A9478.unk128[i].unk0;
        u8 slot = D_800A9478.unk128[i].unk2;
        u16 pic;

        if (id > 0) {
            s32 x;
            s32 y;
            s32 w;

            pic = func_8000AB9C(id, slot) + 0x45B3;
            func_80114294_ovl3(&g, pic, r->x0, r->y0, r->x1, r->y1, 0xFF);
            if (D_800AA050.unk34 >= 0) {
                if ((func_8000AE38(D_800A3E48.unk68[D_800AA050.unk34].unk2[0]) == id && D_800A3E48.unk68[D_800AA050.unk34].unk4[0] == slot)
                    || (func_8000AE38(D_800A3E48.unk68[D_800AA050.unk34].unk2[1]) == id && D_800A3E48.unk68[D_800AA050.unk34].unk4[1] == slot)) {
                    func_80114294_ovl3(&g, 0x45B1, r->x0, r->y0 + 9, r->x1, r->y1 + 9, 0xFF);
                }
            }
            x = (q->x0 + q->x1) / 2;
            y = (q->y0 + q->y1) / 2;
            w = r->x1 - r->x0;
#ifdef TARGET_PC
            /* PC: overlay 1 takes the name as a MenuKey (port_decls.h); the N64 passes its address as a number. */
            u8 *name = func_8000A888(id, slot);
            func_800DCB14_ovl1(&g, menu_key_text(name), x, y, 0xFF, 0x30, w, 0xC);
#else
            func_800DCB14_ovl1(&g, func_8000A888(id, slot), x, y, 0xFF, 0x30, w, 0xC);
#endif
            arg1 += 4;
        } else {
            switch (func_801091F0_ovl3()) {
            case 2:
            case 7:
            case 8:
                n = i + 1;
                break;
            default:
                n = D_800A9478.unk128[i].unk3;
                if (i & 1) {
                    if (n == D_800A9478.unk128[i - 1].unk3) {
                        n = 0;
                    }
                }
                break;
            }
            if (i == D_800BD948) {
                pic = func_8000AB9C(part->unk62, part->unk60 & 3) + 0x45B3;
                func_80114294_ovl3(&g, pic, r->x0, r->y0, r->x1, r->y1, 0xFF);
                func_80113DB4_ovl3(&g, arg1, 0x459D, 0, r->x0 - 9, r->y0 - 6, r->x1 + 9, r->y1 + 6, 4, D_80149FB4 * 5 - 0x80);
                func_80114294_ovl3(&g, 0x459C, r->x0 - 9, r->y0 - 6, r->x1 + 9, r->y1 + 6, 0xFF);
                func_80114294_ovl3(&g, D_80149FBC[n], q->x0, q->y0, q->x1, q->y1, 0xFF);
                func_80113DB4_ovl3(&g, arg1, D_80149FC8[n], n + 4, q->x0, q->y0, q->x1, q->y1, 4, D_80149FB4 * 5 - 0x80);
                arg1 += 4;
            } else {
                func_80114294_ovl3(&g, D_80149FBC[n], arg7[i].x0, arg7[i].y0, arg7[i].x1, arg7[i].y1, 0xFF);
                func_80114294_ovl3(&g, 0x459C, r->x0, r->y0, r->x1, r->y1, 0xFF);
            }
        }
        r++;
        q++;
    }
    if (arg2 >= 0) {
        q = &D_8014A4E4[arg2];
        func_80114294_ovl3(&g, 0x459E, q->x0, q->y0, q->x1, q->y1, 0xFF);
        switch (arg2) {
        case 1:
            if (D_800A9478.unk104 & 2) {
                func_80114294_ovl3(&g, 0x45AE, 0x174, 0x46, 0x18E, 0x50, 0xFF);
                func_80114294_ovl3(&g, 0x45AE, 0x174, 0x7D, 0x18E, 0x87, 0xFF);
            }
            break;
        case 3:
            func_80114294_ovl3(&g, 0x45AE, 0x174, 0x46, 0x18E, 0x50, 0xFF);
            break;
        case 5:
            func_80114294_ovl3(&g, 0x45AF, 0x131, 0x78, 0x186, 0x87, 0xFF);
            func_80113DB4_ovl3(&g, arg1, 0x45B0, 5, 0x131, 0x78, 0x186, 0x87, 6, 0x80);
            break;
        case 6:
            func_80114294_ovl3(&g, 0x45AF, 0x131, 0x52, 0x186, 0x61, 0xFF);
            func_80113DB4_ovl3(&g, arg1, 0x45B0, 5, 0x131, 0x52, 0x186, 0x61, 6, 0x80);
            break;
        case 7:
            func_80114294_ovl3(&g, 0x45AE, 0x174, 0x46, 0x18E, 0x50, 0xFF);
            func_80114294_ovl3(&g, 0x45AF, 0x17C, 0x73, 0x1D1, 0x82, 0xFF);
            func_80113DB4_ovl3(&g, arg1, 0x45B0, 5, 0x17C, 0x73, 0x1D1, 0x82, 6, 0x80);
            break;
        }
    }
    *arg0 = g;
}
