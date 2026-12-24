#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { \
    GW(pkt, _SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12), _SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); \
    GW(pkt, 0xE1000000, _SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16)); \
    GW(pkt, 0xF1000000, _SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)); \
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Out;

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    u16 unk4;
    s8 unk6;
    s8 unk7;
} Res;

typedef struct {
    u8 pad0[8];
    Res unk8[1];
} S800A84F0;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[8];
} Rec;

typedef struct {
    u8 pad0[0x68];
    Rec unk68[1];
} S800A8458;

typedef struct {
    u8 pad0[0x28];
    s16 unk28;
} S800A875C;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

extern S800A9478 D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A84F8, the rows at D_800A84F0 + 8 */
extern S800A84F0 D_800A84F0;
#endif
extern S800A8458 D_800A8458;
extern S800A875C D_800A875C;
extern s32 D_8015B810;
extern s32 D_801582C0;
extern u16 D_80105EA0[4];
extern u8 D_80105A30[4];
extern u8 D_8014A5A8;
extern u16 D_80147F60[];
#ifndef TARGET_PC /* on PC, port_decls.h declares overlay 1's lists D_800F3748, D_800F3780 and D_800F37B0 */
extern u8 D_F3748[];
extern u8 D_F3780[];
extern u8 D_F37B0[];
#endif

u8 *func_80007FF8(u8 *);
u8 *func_8000A888(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 */
s32 func_800E06D8_ovl1(Gfx **, s32);
#endif
u8 *func_800DD91C_ovl1(s32, s32);
u8 *func_8010ACD4_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010AD2C_ovl3 */
s32 func_8010AD2C_ovl3(s32);
#endif
u8 *func_80112C34_ovl3(s32);
void func_801158A8_ovl3(Gfx **, u8 *, s32, s32, s32, s32);
void func_80115B34_ovl3(Gfx **, s32, s32, s32);
void func_80116774_ovl3(Gfx **, s32, s32);
void func_801168C4_ovl3(Gfx **, s32, s32, s32);
void func_80116950_ovl3(Out *, s32, s32);

/* func_80116A18_ovl3 - name: drawResultRow(gfx, index, y, alpha)
 *
 * Draws one row of results at height y: a dark bar; the names of the two sides, one or two names each, of the
 * wrestlers and costumes D_80105EA0 and D_80105A30 when index has bit 7 (inferred: the match just played), else of
 * the result D_800A84F0 +8 [index]; the arrows; and either the marks of the result (func_80116950_ovl3,
 * func_801168C4_ovl3) with the time and the finish's text, or for no result the picture D_80147F60[13] and the two
 * slots' small pictures (func_80115B34_ovl3).
 */
void func_80116A18_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Out out;
    Gfx *g = *arg0;
    u8 *name0; /* also the text at the end */
    u8 *name1 = NULL; /* also the rest of that text */
    u8 *name2;
    u8 *name3 = NULL;
    u32 flags;
    s32 result;
    s32 slot0;
    s32 slot1;
    s32 min;
    s32 sec;
    s32 id;
    s32 y;

#ifdef TARGET_PC
    /* PC: the lists' addresses through port.h's port_dl_write_addr; the N64 writes their physical addresses. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call overlay 1's list D_800F3780 */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call overlay 1's list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
#endif
    GW(g++, 0xE200001C, 0x504240);
    GW(g++, 0xFA000000, (arg3 / 2) & 0xFF);
    GW(g++, 0xFC51FEA3, 0x44FE773B);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    GW(g++, 0x02100000, 0x4000FF80);
    GW(g++, 0x02100002, 0x4000FF80);
    GW(g++, 0x02100004, 0x4000FF80);
    GW(g++, 0x02100006, 0x4000FF80);
    GW(g++, 0x02180000, VXY(0x20, arg2 - 0x12));
    GW(g++, 0x02180002, VXY(0x1C0, arg2 - 0x12));
    GW(g++, 0x02180004, VXY(0x20, arg2 + 0x12));
    GW(g++, 0x02180006, VXY(0x1C0, arg2 + 0x12));
    GW(g++, 0x07000206, 0x604);
#ifdef TARGET_PC
    /* PC: the list's address through port_dl_write_addr, as above. */
    port_dl_write_addr(g++, 0xDE000000, D_800F37B0); /* DL: call overlay 1's list D_800F37B0 */
#else
    GW(g++, 0xDE000000, D_F37B0);
#endif
    flags = D_800A9478.unk104;
    if (arg1 & 0x80) {
        result = D_8015B810;
        min = D_800A8458.unk68[D_800A875C.unk28 - 1].unk0;
        sec = D_800A8458.unk68[D_800A875C.unk28 - 1].unk2;
        id = D_801582C0 + 0xF0;
        if (flags & 0x11) {
            name0 = func_8000A888(D_80105EA0[0], D_80105A30[0]);
            name2 = func_8000A888(D_80105EA0[1], D_80105A30[1]);
        } else {
            name0 = func_8000A888(D_80105EA0[0], D_80105A30[0]);
            name1 = func_8000A888(D_80105EA0[1], D_80105A30[1]);
            name2 = func_8000A888(D_80105EA0[2], D_80105A30[2]);
            name3 = func_8000A888(D_80105EA0[3], D_80105A30[3]);
        }
    } else {
#ifdef TARGET_PC
        /* PC: the rows at D_800A84F0 + 8 are D_800A84F8 (port_decls.h's SaveEntry; the N64 reads +4 with lhu). */
        result = D_800A84F8[arg1].unk2;
        min = D_800A84F8[arg1].unk0;
        sec = D_800A84F8[arg1].unk1;
        id = (u16)D_800A84F8[arg1].unk4;
        slot0 = func_8010AD2C_ovl3(D_800A84F8[arg1].unk6);
        slot1 = func_8010AD2C_ovl3(D_800A84F8[arg1].unk7);
        if (flags & 0x11) {
            name0 = func_8010ACD4_ovl3(D_800A84F8[arg1].unk6);
            name2 = func_8010ACD4_ovl3(D_800A84F8[arg1].unk7);
        } else {
            name0 = func_8010ACD4_ovl3(D_800A84F8[arg1].unk6 * 2);
            name1 = func_8010ACD4_ovl3((D_800A84F8[arg1].unk6 * 2) | 1);
            slot0 += 2;
            name2 = func_8010ACD4_ovl3(D_800A84F8[arg1].unk7 * 2);
            slot1 += 2;
            name3 = func_8010ACD4_ovl3((D_800A84F8[arg1].unk7 * 2) | 1);
        }
#else
        result = D_800A84F0.unk8[arg1].unk2;
        min = D_800A84F0.unk8[arg1].unk0;
        sec = D_800A84F0.unk8[arg1].unk1;
        id = D_800A84F0.unk8[arg1].unk4;
        slot0 = func_8010AD2C_ovl3(D_800A84F0.unk8[arg1].unk6);
        slot1 = func_8010AD2C_ovl3(D_800A84F0.unk8[arg1].unk7);
        if (flags & 0x11) {
            name0 = func_8010ACD4_ovl3(D_800A84F0.unk8[arg1].unk6);
            name2 = func_8010ACD4_ovl3(D_800A84F0.unk8[arg1].unk7);
        } else {
            name0 = func_8010ACD4_ovl3(D_800A84F0.unk8[arg1].unk6 * 2);
            name1 = func_8010ACD4_ovl3((D_800A84F0.unk8[arg1].unk6 * 2) | 1);
            slot0 += 2;
            name2 = func_8010ACD4_ovl3(D_800A84F0.unk8[arg1].unk7 * 2);
            slot1 += 2;
            name3 = func_8010ACD4_ovl3((D_800A84F0.unk8[arg1].unk7 * 2) | 1);
        }
#endif
    }
    if (flags & 0x11) {
        func_801158A8_ovl3(&g, name0, 0xB0, arg2, 0x78, 0x10);
    } else {
        func_801158A8_ovl3(&g, name0, 0xB0, arg2 - 8, 0x78, 0x10);
        func_801158A8_ovl3(&g, name1, 0xB0, arg2 + 8, 0x78, 0x10);
    }
    if (flags & 0x15) {
        func_801158A8_ovl3(&g, name2, 0x130, arg2, 0x78, 0x20);
    } else {
        func_801158A8_ovl3(&g, name2, 0x130, arg2 - 8, 0x78, 0x20);
        func_801158A8_ovl3(&g, name3, 0x130, arg2 + 8, 0x78, 0x20);
    }
    func_80116774_ovl3(&g, 0xF0, arg2);
    if (result != 0) {
        func_80116950_ovl3(&out, result, (flags >> 2) & 1);
        if (D_8014A5A8 == 0) {
            D_8014A5A8 = 1;
        }
        if (out.unk0 < 0) {
            func_801168C4_ovl3(&g, 2, 2, arg2);
            func_801168C4_ovl3(&g, 2, 3, arg2);
            func_801168C4_ovl3(&g, 2, 1, arg2);
        } else {
            func_801168C4_ovl3(&g, out.unk0, out.unk8, arg2);
            func_801168C4_ovl3(&g, out.unk4, out.unkC, arg2);
        }
        name0 = func_80112C34_ovl3(id);
        if (name0 != NULL) {
            name1 = func_80007FF8(name0);
            if (*name1 != 0) {
                y = arg2 - 0xC;
            } else {
                y = arg2 - 8;
            }
            func_801158A8_ovl3(&g, func_800DD91C_ovl1(min, sec), 0xF0, y, 0x70, 0);
            y = arg2;
            if (*name1 == 0) {
                y = arg2 + 8;
            }
            func_801158A8_ovl3(&g, name0, 0xF0, y, 0x70, 0x40);
            if (*name1 != 0) {
                func_801158A8_ovl3(&g, name1, 0xF0, arg2 + 0xC, 0x70, 0x40);
            }
        }
    } else {
        GW(g++, 0xE3000C00, 0);
        if (func_800E06D8_ovl1(&g, D_80147F60[13]) != 0) {
            gSPTextureRectangle(g++, 0xE0 << 2, (arg2 - 0x10) << 2, 0x100 << 2, (arg2 + 0x10) << 2, 0, 0, 0, 0x400, 0x400);
        }
        if (slot0 >= 0) {
            func_80115B34_ovl3(&g, slot0, 0xC0, arg2);
            func_80115B34_ovl3(&g, slot1, 0x120, arg2);
        }
    }
    *arg0 = g;
}
