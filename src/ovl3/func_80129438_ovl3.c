#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u8 pad4A[0x18];
    u16 unk62;
    s32 unk64;
    Sub *unk68;
} Part;

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    s32 unk4;
} Info;

extern u16 *D_801064A8;
extern u8 D_8014E1BC[];
extern u8 D_8014E1C0[];
extern u8 D_8014E1C8[];
extern u8 D_8014E1CC[];

s32 func_800E83A0_ovl1(s32, s32);
s32 func_800E845C_ovl1(s32, s32);
Info *func_800E859C_ovl1(s32, s32);
s32 func_800E86EC_ovl1(s32);
void func_80129144_ovl3(s32 *, Pos *, s32, s32, s32, s32, s32);
s32 func_801293BC_ovl3(Info *);
s32 func_801293F4_ovl3(s32);

/* func_80129438_ovl3 - name: drawMoveRow(gfx, part, number, index, offsetY, flags)
 *
 * Draws one row of a wrestler's move list (inferred) for move slot index (D_801064A8): its number, name
 * (func_800E83A0_ovl1), the texts of func_801293BC_ovl3 and func_801293F4_ovl3 for its row of func_800E859C_ovl1, two
 * marks by its bits 0x2000 and 0x4000, its move number and its second name.
 */
void func_80129438_ovl3(s32 *arg0, Part *arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5) {
    s32 g;
    Pos *p;
    u16 move;
    Info *info;
    s32 flags;
    s32 a;
    s32 b;
    s32 n;

    g = *arg0;
    p = arg1->unk68->unk4;
    move = D_801064A8[arg3];
    info = func_800E859C_ovl1(arg3, move & 0xFFF);
    if (func_800E845C_ovl1(arg3, -1) == 0 || func_800E86EC_ovl1(arg3) == 0) {
        flags = 0x1E80;
    } else {
        flags = info->unk4 & 0x1E80;
    }
    if ((arg1->unk62 & 0x8000) && arg1->unk48 == 0) {
        a = (s32)D_8014E1BC;
        b = 0;
    } else {
        b = func_801293BC_ovl3(info);
        a = func_801293F4_ovl3(info->unk0);
    }
    if ((arg5 & 1) && (move & 0x8000)) {
        func_80129144_ovl3(&g, p + 5, 1, (s32)D_8014E1C0, 8, arg4 + 12, arg5 | 0x100);
    }
    arg5 |= 0x30;
    if (arg2 != 0) {
        func_80129144_ovl3(&g, p, 1, arg2 | 0x40000000, 0x18, arg4, arg5);
    }
    func_80129144_ovl3(&g, p + 1, 3, func_800E83A0_ovl1(arg3, -1), 0x140, arg4, arg5 | 0x30);
    arg4 += 12;
    func_80129144_ovl3(&g, p + 10, 1, b, 8, arg4, arg5);
    func_80129144_ovl3(&g, p + 7, 1, a, 8, arg4, arg5);
    if (!(arg1->unk62 & 0x8000) || arg1->unk48 != 0) {
        n = (move & 0x2000) ? 0x400 : 0x500;
        func_80129144_ovl3(&g, p + 8, 1, (flags == 0) ? (s32)D_8014E1CC : 0, 8, arg4, arg5 | n);
        n = (move & 0x4000) ? 0x100 : 0x500;
        func_80129144_ovl3(&g, p + 9, 1, (flags == 0) ? (s32)D_8014E1C8 : 0, 8, arg4, arg5 | n);
    }
    func_80129144_ovl3(&g, p + 5, 1, (move & 0xFFF) | 0x40000000, 0x18, arg4, arg5);
    func_80129144_ovl3(&g, p + 6, 1, func_800E83A0_ovl1(arg3, move & 0xFFF), 0x100, arg4, arg5 | 0x700);
    *arg0 = g;
}
