#include "common.h"

typedef struct E {
    u8 p0[0x20]; s16 h20, h22, h24; u8 p26[2]; s16 h28, h2A, h2C;
    u8 p2E[0x72]; s16 hA0, hA2, hA4; u8 pA6[2]; s16 hA8, hAA, hAC;
    u8 pAE[0x19E]; s16 h24C, h24E, h250, h252; u8 f254, f255, f256, f257; s16 h258; s16 h25A[3];
    u8 p260[0xC]; s8 b26C, b26D; u8 p26E[2];
} E;
extern s16 D_80048A48[], D_80048AA4[], D_8004F85C[];
extern u16 D_8004D254[], D_800490AC[], D_8004912C[], D_8004D528[], D_8004FE8C[];
extern u8 D_8004CF98[], D_8004EB98[], D_8004F288[], D_8004D354[], D_8004D568[], D_8004D3CC[];
#ifdef TARGET_PC
extern u8 D_8004FE58[], D_8004FE68[], D_8004FE78[][6], D_8004FFD0[], D_8004FF90[], D_8004FFB0[];
/* PC: D_8004FFAA names an address before a table at 0x8004FFF0, which the code reaches with its smallest index, 0x46.
 * That table has no name of its own: it lies behind the 32 bytes at D_8004FFD0, so the PC counts from them. */
#define D_8004FFAA ((u8 *)((uptr)D_8004FFD0 - 0x26))
#else
extern u8 D_8004FE58[], D_8004FE68[], D_8004FE78[][6], D_8004FFAA[], D_8004FFD0[], D_8004FF90[], D_8004FFB0[];
#endif
extern s8 D_8004D4DC[], D_8004F26C[], D_8004F004[];
extern void *D_80048A78[], *D_80048AD4[], *D_8004918C[], *D_8004D234[], *D_8004D508[], *D_8004FC48[];
extern void *D_8004FCDC[], *D_8004EE4C[], *D_8004F2C8[], *D_8004EF84[];
extern void **D_8004CF64[], **D_8004D4E8[], **D_8004EB60[], **D_8004F824[], **D_8004F278[];
#ifdef TARGET_PC
/* PC: the 20 addresses at D_8004913C are one table. The code reads its entries 0 to 9 by that name, and entries 10 to
 * 19 as D_80049148 with 7 to 16, so D_80049148 is entry 3 of it. */
extern u16 **D_8004913C[20];
#define D_80049148 (D_8004913C + 3)
#else
extern u16 **D_8004913C[], **D_80049148[];
#endif
extern u8 *D_8004D018[], *D_8004EC18[], *D_8004F89C[];
extern u8 D_8004FDD8[], D_8004FD40[], D_8004FD50[], D_8004FD64[], D_8004FD70[], D_8004FD7C[], D_8004FDA4[], D_8004FDAC[];
extern u8 D_8004FDB4[], D_8004FDB8[], D_8004FDBC[], D_8004FDC4[], D_8004FDC8[], D_8004FDCC[], D_8004FDD0[], D_8004FDE0[];
extern u8 D_80091CB4, D_80097FD8, D_800A8970;
void bzero(void *, s32);
void bcopy(void *, void *, s32);
void func_8001858C(void *, void *, s32, s32);
void func_800186D4(void *, void *, void *, void *);
void func_800187B0(void *, void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80018808 */
void func_80018808(void *, void *, void *, void *);
#endif
void func_80018888(void *, void *);
void func_800188FC(void *, void *, s16, s16);
s32 func_8001A97C(s8);

void func_80018A3C(void *src, E *e) {
    u8 buf[0x40];
    u8 *s;
    u16 sp56, sp5E;
    s16 mode, type, a, c;
    u8 f;
    s32 i;
    s16 k;
    u32 j;
    u16 *pp;

    if (D_800A8970) f = e->f254 & 0x20; else f = 0;
    bzero(e, 0x270);
    e->f254 = f;
    s = buf;
    bcopy(src, s, 0x3F);
    if ((e->f255 = buf[1]) >= 8) e->f255 = 0;
    if ((e->f256 = buf[0x13]) >= 8) e->f256 = 0;
    for (j = 0; j < 3; j++) e->h25A[j] = 0;
    mode = D_80048A48[(s8)s[0]];
    type = (s8)s[3];
    type = (u32)type < 0x80 ? type : 0;
    a = (s8)s[6];
    a = (u32)a < 0x7D ? a : 0;
    if (mode >= 6 && a == 0 && (type < 0x46 || D_8004FFAA[type] == 0)) a = 0x4E;
    c = (s8)s[9];
    c = (u32)c < 0x20 ? c : 0;
    if (D_8004FFD0[c]) e->f254 |= 0x40;
    a = (c != 0xC) ? a : 0;
    if (D_8004FF90[c] && D_80091CB4) e->f254 |= 0x80;
    if (s[0x12] < 0x20) func_80018808(&s[0x12], (u8 *)e + 0x218, D_8004918C[(s8)s[0x12]], D_8004FDD8);
    func_800186D4(s, e, D_80048A78[mode], D_80048AD4[D_80048AA4[(s8)s[0]]]);
    e->h20 = 0x14FF;
    e->h22 = 0x1F6A;
    if (mode < 6) e->h24 = 0x1F6B; else e->h24 = 0x1F6D;
    if (mode < 6) { e->h2C = 0x1F6B; e->h2A = 0x1F6C; } else { e->h2C = 0x1F6D; e->h2A = 0x1F6E; }
    if ((u32)(s[0x36] - 1) < 9 && (e->f254 & 0x40)) {
        func_800188FC(e, s, mode, (s8)s[0x36] - 1);
    } else {
        if (mode < 6) {
            e->h28 = D_8004913C[(s8)s[0xC]][(s8)s[0x12]][0];
            e->hA0 = D_8004913C[(s8)s[0xC]][(s8)s[0x12]][1];
        } else {
            e->h28 = D_80049148[(s8)s[0xC]][(s8)s[0x12] - 22][0];
            e->hA0 = D_80049148[(s8)s[0xC]][(s8)s[0x12] - 22][1];
        }
        e->hA8 = 0;
        e->hAC = 0;
        e->hAA = 0;
    }
    if (s[0xF] < 0x7F) {
        e->hA2 = D_8004D254[(s8)s[0xF]] + 1;
        e->hA4 = D_8004D254[(s8)s[0xF]];
    }
    sp56 = D_8004CF98[type];
    func_800187B0(e, D_8004CF64[sp56][mode], D_8004FD40);
    func_80018808(&s[3], (u8 *)e + 0xE0, D_8004D018[type], D_8004FD50);
#ifdef TARGET_PC
    /* PC: the low byte of the list's number at +0x22, whatever the byte order. */
    func_8001858C(e, &s[4], mode & 0xFF, ((u16 *)D_8004D018[type])[0x11] & 0xFF);
#else
    func_8001858C(e, &s[4], mode & 0xFF, D_8004D018[type][0x23]);
#endif
    sp5E = D_8004EB98[a];
    if (a != 0) {
        func_800187B0(e, D_8004EB60[sp5E][mode], D_8004FD64);
        func_80018808(&s[6], (u8 *)e + 0x124, D_8004EC18[a], D_8004FD70);
#ifdef TARGET_PC
        /* PC: the low byte of the list's number at +0x16, whatever the byte order. */
        func_8001858C(e, &s[7], mode & 0xFF, ((u16 *)D_8004EC18[a])[0xB] & 0xFF);
#else
        func_8001858C(e, &s[7], mode & 0xFF, D_8004EC18[a][0x17]);
#endif
    }
    if ((u32)(s[0x1E] - 1) < 7) {
        func_800187B0(e, D_8004D4E8[(s8)s[0x1E]][D_8004D4DC[mode]], D_8004FDA4);
        func_80018808(&s[0x1E], (u8 *)e + 0x194, D_8004D508[(s8)s[0x1E]], D_8004FDAC);
        if ((s8)s[0x1E] == 7) e->f254 |= 8;
    }
    if (c != 0) {
        func_800187B0(e, D_8004F824[D_8004F85C[c]][mode], D_8004FD7C);
        func_80018808(&s[9], (u8 *)e + 0x150, D_8004F89C[c], D_8004FD7C);
#ifdef TARGET_PC
        /* PC: the low byte of the list's number at +0x22, whatever the byte order. */
        func_8001858C(e, &s[0xA], mode & 0xFF, ((u16 *)D_8004F89C[c])[0x11] & 0xFF);
#else
        func_8001858C(e, &s[0xA], mode & 0xFF, D_8004F89C[c][0x23]);
#endif
        k = *(s16 *)(D_8004F89C[c] + 0x22);
        if (k >= 0x48) func_800188FC(e, s, mode, k - 0x41);
        if (c == 0x1C || c == 0x1E || c == 0x1F) {
            if (mode < 6) pp = D_8004913C[(s8)s[0xC]][0];
            else pp = D_80049148[(s8)s[0xC]][0];
            e->hA0 = pp[1];
        }
    }
    if ((u32)(s[0x21] - 1) < 7) func_80018808(&s[0x21], (u8 *)e + 0x1AC, D_8004D234[(s8)s[0x21]], D_8004FDB4);
    if ((u32)(s[0x24] - 1) < 7) func_80018808(&s[0x24], (u8 *)e + 0x1B4, D_8004D234[(s8)s[0x24]], D_8004FDB8);
    if ((u32)(s[0x33] - 1) < 0x1D && D_8004FC48[(s8)s[0x33]]) func_80018888(e, s);
    if ((u32)(s[0x27] - 1) < 7) func_80018808(&s[0x27], (u8 *)e + 0x1DC, D_8004FCDC[(s8)s[0x27]], D_8004FDBC);
    if ((u32)(s[0x2A] - 1) < 0xF) func_80018808(&s[0x2A], (u8 *)e + 0x1BC, D_8004EE4C[(s8)s[0x2A]], D_8004FDC4);
    if ((u32)(s[0x2D] - 1) < 0xF) func_80018808(&s[0x2D], (u8 *)e + 0x1C4, D_8004EE4C[(s8)s[0x2D]], D_8004FDC8);
    if (s[0x30] < 0x40) {
        u8 m = D_8004F288[(s8)s[0x30]];
        if (m) func_800187B0(e, D_8004F278[m][D_8004F26C[mode]], D_8004FDCC);
        func_80018808(&s[0x30], (u8 *)e + 0x1CC, D_8004F2C8[(s8)s[0x30]], D_8004FDD0);
    }
    if ((u32)(s[0x18] - 1) < 0x1F) {
        s32 add;
        if ((s8)e->f255 < 4) {
            add = 1;
        } else {
            add = (-((s8)e->f255 >= 6) & 3) | 2;
        }
        e->h250 = D_8004D528[(s8)s[0x18]];
        e->h252 = D_8004D528[(s8)s[0x18]] + add;
        if ((s8)s[0xF] < 0x76) {
            if ((s8)s[0x18] < 0x20) e->b26C = D_8004D354[(s8)s[0xF]] - D_8004D568[(s8)s[0x18]];
        }
    } else {
        e->h250 = 0;
    }
    if ((u32)(s[0x1B] - 1) < 0x1F) {
        func_80018808(&s[0x1B], (u8 *)e + 0x22C, D_8004EF84[(s8)s[0x1B]], D_8004FDE0);
        if ((s8)s[0xF] < 0x76) {
            if ((s8)s[0x1B] < 0x20) {
                s8 d = D_8004F004[(s8)s[0x1B]];
                if (d >= 0) e->b26D = D_8004D3CC[(s8)s[0xF]] - d;
            }
        }
    }
    i = (s8)s[0x15];
    if (i >= 0 && i < func_8001A97C(s[0x12])) {
        e->h24C = D_800490AC[(s8)s[0x15]];
        e->h24E = D_8004912C[(s8)e->f256];
    }
    if (mode < 6) e->f254 |= 0x10; else e->f254 &= 0xEF;
    if (D_80097FD8 == 3) e->h258 = D_8004FE8C[(s8)s[0xF]]; else e->h258 = 0;
    {
        u8 g = D_8004FE78[D_8004FE58[sp5E]][D_8004FE68[sp56]];
        e->f257 = g;
        if (D_8004FFB0[c]) e->f257 = g | 0x80;
    }
}
