#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern u8 D_F37B0[];
extern char D_80145448[][8]; /* an index base: the first real index is larger */

extern char D_80154AB0[]; /* " \?\?" */
extern char D_80154AB8[]; /* "\?\?\?" */
extern char D_80154AC0[]; /* "!!!" */

s32 func_801091F0_ovl3(void);
s32 func_8003D7C0(char *);
char *func_8000A830(s32, s32);
s32 func_8000A958(s32, s32);
s32 func_8000AA80(s32, s32);
s32 func_80113D90_ovl3(s32);
void func_80114294_ovl3(Gfx **, u16, s32, s32, s32, s32, u8);
void func_800DCB14_ovl1();

/* func_80113A30_ovl3 - name: drawWrestlerFacts(gfx, id, costume, alpha)
 *
 * Draws the facts of wrestler id in costume at alpha: his name (func_8000A830; in game mode 0xC an empty name is
 * replaced by D_80145448[id]), a text or picture key from func_8000A958 (0x24 to 0x26 the texts D_80154AB0 to
 * D_80154AC0, else picture n + 0x3C), one from func_8000AA80 (below 0x1F4 the number key n + 0x64, 0x1F4 to 0x1F6 the
 * same texts, 0x1F7 key 0x190), the line "$8 $9    Type" with costume + 1, and picture 0x4598 scaled by alpha.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *
 * Worth knowing:
 *   - Each key goes to func_800DCB14_ovl1; the N64 keeps a text's address and a number in the same char *.
 */
void func_80113A30_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    char *text;
    s32 flags;
    s32 n;
    s32 w;
    s32 h;

    GW(g++, 0xDE000000, D_F37B0);
    GW(g++, 0xFA000000, arg3 & 0xFF);
    if (func_801091F0_ovl3() == 0xC && func_8003D7C0(func_8000A830(arg1, arg2)) == 0) {
        func_800DCB14_ovl1(&g, D_80145448[arg1], 0x7D, 0xC6, arg3, 0x8030, 0xA5, 0x12);
    } else {
        func_800DCB14_ovl1(&g, func_8000A830(arg1, arg2), 0x7D, 0xC6, arg3, 0x8030, 0xA5, 0x12);
    }
    n = func_8000A958(arg1, arg2);
    switch (n) {
    case 0x24:
        flags = 0xC30;
        text = D_80154AB0;
        break;
    case 0x25:
        flags = 0xC30;
        text = D_80154AB8;
        break;
    case 0x26:
        flags = 0xC30;
        text = D_80154AC0;
        break;
    case 0x27:
        n = 0x12;
    default:
        flags = 0xC30;
        text = (char *)func_80113D90_ovl3(n);
        break;
    }
    func_800DCB14_ovl1(&g, text, 0xF0, 0xBC, arg3, flags, 0x46, 0x12);
    n = func_8000AA80(arg1, arg2);
    if (n < 0x1F4) {
        text = (char *)(n + 0x64);
        flags = 0x470;
    } else {
        switch (n) {
        case 0x1F4:
            flags = 0x430;
            text = D_80154AB0;
            break;
        case 0x1F5:
            flags = 0x430;
            text = D_80154AB8;
            break;
        case 0x1F6:
            flags = 0x430;
            text = D_80154AC0;
            break;
        case 0x1F7:
            text = (char *)0x190;
            flags = 0x470;
            break;
        }
    }
    func_800DCB14_ovl1(&g, text, 0x131, 0xBC, arg3, flags, 0x32, 0x12);
    func_800DCB14_ovl1(&g, "$8 $9    Type", 0x104, 0xCD, arg3, 0x430, 0x5A, 0x12);
    func_800DCB14_ovl1(&g, arg2 + 1, 0x140, 0xCD, arg3, 0x30, 0x1E, 0x12);
    w = arg3 * 13 / 255;
    h = arg3 * 11 / 255;
    func_80114294_ovl3(&g, 0x4598, 0x140 - w, 0xCD - h, 0x140 + w, 0xCD + h, 0xFF);
    *arg0 = g;
}
