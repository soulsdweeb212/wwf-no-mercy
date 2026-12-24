#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[0xB];
    u16 unk62;
} Part;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Bracket;

typedef struct {
    u8 pad0[0x14];
    Bracket unk14;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Ring;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

typedef struct {
    u8 pad0[2];
    s8 unk2;
    u8 pad3[3];
    s8 unk6;
    s8 unk7;
} Info;

typedef struct {
    u8 pad0[8];
    Info unk8[1];
} Infos;

extern Ring D_800A10E4;
extern Game D_800A9478;
extern Infos D_800A84F0;
extern u32 D_80156960;
extern void *D_80158328;

void func_80146690_ovl3(Gfx **, void **, Bracket *);
void func_801264E8_ovl3(Gfx **, Part *, s32, s32);
void func_80147A20_ovl3(Bracket *, s8, s16 (*)[2]);
void func_80126124_ovl3(Gfx **, Part *, s16 *, s32, s32);
void func_80126418_ovl3(Gfx **, Part *, s16 (*)[2], s16 *, Info *, s32);

/* func_80126624_ovl3 - name: drawBracket(gfx, part)
 *
 * Draws a whole bracket (inferred): its lines (func_80146690_ovl3, with the bracket's record D_800A10E4 + 0x14), the
 * last round's boxes (func_801264E8_ovl3, for 9 entrants or more) and the box of the last row's first entrant
 * (inferred: the winner), then for each match of
 * D_800A84F0 + 8 from the last to the first its places (func_80147A20_ovl3), the box at its join
 * (func_80126418_ovl3) and the boxes of both entrants (func_80126124_ovl3, the winner lit). The current match
 * (D_800A10E4 + 0x30 when + 0x24 is 1) is marked.
 */
void func_80126624_ovl3(Gfx **arg0, Part *arg1) {
    s16 pos[3][2];
    s16 edge[4];
    Gfx *g;
    Info *p;
    s32 cur;
    s32 flags;
    s32 n;
    s32 bit;
    s32 done;
    s32 now;

    g = *arg0;
    if (D_800A10E4.unk14.unk10 == 1) {
        cur = D_800A10E4.unk30;
    } else {
        cur = -1;
    }
    D_80156960 = 0;
    D_800A10E4.unk14.unkC = arg1->unk56;
    func_80146690_ovl3(&g, &D_80158328, &D_800A10E4.unk14);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg1->unk62 != 0) {
        flags = D_800A10E4.unk14.unk4 | 0x800;
    } else {
        flags = D_800A10E4.unk14.unk4;
    }
    if (D_800A9478.unk112 >= 9) {
        func_801264E8_ovl3(&g, arg1, cur, flags);
        pos[2][0] = 0;
        pos[2][1] = 0x18;
        n = D_800A9478.unk112 - 3;
    } else {
        func_80147A20_ovl3(&D_800A10E4.unk14, D_800A9478.unk112 - 2, pos);
        n = D_800A9478.unk112 - 2;
    }
    bit = (cur == D_800A9478.unk112 - 1) << 8;
    func_80126124_ovl3(&g, arg1, pos[2], D_800A84F0.unk8[D_800A9478.unk112 - 1].unk6, flags | bit);
    for (; n >= 0; n--) {
        p = &D_800A84F0.unk8[n];
        func_80147A20_ovl3(&D_800A10E4.unk14, n, pos);
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        bit = (arg1->unk62 != 0) << 11;
        done = (p->unk2 != 0) << 10;
        now = (n == cur) << 8;
        flags = D_800A10E4.unk14.unk4 | bit | done | now;
        if (pos[0][0] != pos[1][0]) {
            func_80126418_ovl3(&g, arg1, pos, edge, p, flags);
        }
        bit = (p->unk2 == 2) << 9;
        func_80126124_ovl3(&g, arg1, pos[0], p->unk6, flags | bit);
        bit = (p->unk2 == 1) << 9;
        func_80126124_ovl3(&g, arg1, pos[1], p->unk7, flags | bit);
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
