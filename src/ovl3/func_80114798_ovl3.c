#include "common.h"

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

typedef struct {
    u8 pad0[0x101];
    s8 unk101;
    u8 pad102[2];
    s32 unk104;
    u8 pad108[0xC];
    s16 unk114;
} S800A9478;

extern S800A9478 D_800A9478;
extern Vtx *D_80155658;
extern s32 D_8015565C;
extern Vtx D_80155770[][0x80];
extern s32 D_80149FB0;
extern s32 D_80149FB4;
extern s32 D_80149FB8;
extern Rect D_80149058[];
extern Rect D_80149078[];
extern Rect D_80149098[];
extern Rect D_801490B8[];
extern Rect D_801490D8[];
extern Rect D_80149118[];
extern Rect D_80149158[];
extern Rect D_80149198[];
extern Rect D_801491D8[];
extern Rect D_80149208[];
extern Rect D_80149238[];
extern Rect D_80149268[];
extern Rect D_80149298[];
extern Rect D_801492C8[];
extern Rect D_801492F8[];
extern Rect D_80149328[];
extern Rect D_80149358[];
extern Rect D_80149388[];
extern Rect D_801493B8[];
extern Rect D_801493E8[];
extern Rect D_80149418[];
extern Rect D_80149458[];
extern Rect D_80149498[];
extern Rect D_801494D8[];
extern Rect D_80149518[];
extern Rect D_80149558[];
extern Rect D_80149598[];
extern Rect D_801495D8[];
extern Rect D_80149618[];
extern Rect D_80149628[];
extern Rect D_80149638[];
extern Rect D_80149648[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_80113DB4_ovl3(Gfx **, Vtx *, u16, s32, s32, s32, s32, s32, s32, u8);
void func_80114294_ovl3(Gfx **, u16, s32, s32, s32, s32, u8);
void func_80114CBC_ovl3(Gfx **, Vtx *);
void func_80114FBC_ovl3(Gfx **, Vtx *, s8, s8, Rect *, Rect *, Rect *, Rect *);

/* func_80114798_ovl3 - name: drawSlotsPanel(gfx)
 *
 * Draws the panel of the match's slots: the frame (pictures 0x45A0 and 0x45A1) and then the slots in the layout that
 * the game mode and the rule flags choose (func_80114FBC_ovl3 with one of nine sets of boxes D_80149058 to D_80149648,
 * or func_80114CBC_ovl3 in modes 1 and 3). Moves the pulse D_80149FB4 between -10 and 10. Takes its vertices from the
 * frame's half of D_80155770.
 *
 * Terms:
 *   game mode    func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags   the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 */
void func_80114798_ovl3(Gfx **arg0) {
    Gfx *g = *arg0;

    D_8015565C = 0;
    D_80155658 = D_80155770[D_80149FB0];
    func_80114294_ovl3(&g, 0x45A0, 0xA, 0xF, 0x104, 0x41, 0xFF);
    func_80113DB4_ovl3(&g, &D_80155658[D_8015565C], 0x45A1, 2, 0xA, 0xF, 0x104, 0x41, 5, D_80149FB4 * 2 - 0x80);
    D_8015565C += 4;
    switch (func_801091F0_ovl3()) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 6:
        if (D_800A9478.unk104 & 0x80) {
            if (D_800A9478.unk104 & 4) {
                func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], 6, 4, D_80149418, D_80149458, D_80149498, D_801494D8);
            } else if (D_800A9478.unk104 & 8) {
                func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], 7, 4, D_80149518, D_80149558, D_80149598, D_801495D8);
            } else {
                func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], 5, 3, D_80149358, D_80149388, D_801493B8, D_801493E8);
            }
        } else if (D_800A9478.unk104 & 0x202) {
            func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], 1, 4, D_801490D8, D_80149118, D_80149158, D_80149198);
        } else if (D_800A9478.unk104 & 4) {
            func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], 2, 3, D_801491D8, D_80149208, D_80149238, D_80149268);
        } else if (D_800A9478.unk104 & 8) {
            func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], 3, 3, D_80149298, D_801492C8, D_801492F8, D_80149328);
        } else {
            func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], 0, 2, D_80149058, D_80149078, D_80149098, D_801490B8);
        }
        break;
    case 1:
        if ((D_800A9478.unk104 & 0x20000) || D_800A9478.unk114 == 4) {
            func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], 1, 4, D_801490D8, D_80149118, D_80149158, D_80149198);
            break;
        }
    case 3:
        func_80114CBC_ovl3(&g, &D_80155658[D_8015565C]);
        break;
    case 8:
        if (D_800A9478.unk101 == 1) {
            func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], -1, 2, D_80149058, D_80149078, D_80149098, D_801490B8);
            break;
        }
    case 7:
        func_80114FBC_ovl3(&g, &D_80155658[D_8015565C], -1, 1, D_80149618, D_80149628, D_80149638, D_80149648);
        break;
    }
    if (D_80149FB8 != 0) {
        D_80149FB4++;
        if (D_80149FB4 > 10) {
            D_80149FB8 = 0;
        }
    } else {
        D_80149FB4--;
        if (D_80149FB4 < -10) {
            D_80149FB8 = 1;
        }
    }
    *arg0 = g;
}
