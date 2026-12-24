#include "common.h"

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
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
    u8 pad0[0x68];
    Sub *unk68;
} Part;
#endif

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
} Info;

extern u16 *D_8010642C;
extern u16 *D_80106678;
extern u8 D_8014E1C4[];

#ifdef TARGET_PC
/* PC: func_800E83A0_ovl1, func_801293BC_ovl3 and func_801293F4_ovl3 return a text's address, and func_80129144_ovl3
 * takes the cursor as a Gfx pointer and the text as a key (port_decls.h, MenuKey), as their definitions do. */
void *func_800E83A0_ovl1(s32 group, s32 index);
Info *func_800E859C_ovl1(s32, s32);
void func_80129144_ovl3(Gfx **gfx, Pos *points, s32 last, MenuKey text, s32 width, s32 offsetY, s32 flags);
u8 *func_801293BC_ovl3(Info *info);
u8 *func_801293F4_ovl3(s32 value);

/* PC: the cursor is a Gfx pointer (an s32 on the N64). Each text that the N64 passes as an s32 is a key: an address
 * through menu_key_text, or menu_key_text_or_none where it can be NULL; a number tagged 0x40000000 stays a number. */
void func_80129750_ovl3(Gfx **gfx, Part *part, s32 index, s32 offsetY, s32 flags) {
    Gfx *g;
    Pos *p;
    Info *info;
    MenuKey text;

    g = *gfx;
    p = part->unk68->unk4;
    info = func_800E859C_ovl1(-1, D_80106678[index]);
    func_80129144_ovl3(&g, p + 5, 1, D_8010642C[index] | 0x40000000, 0x18, offsetY, flags);
    text = menu_key_text_or_none(func_800E83A0_ovl1(-1, D_80106678[index]));
    func_80129144_ovl3(&g, p + 6, 1, text, 0x100, offsetY, flags);
    text = menu_key_text(func_801293BC_ovl3(info));
    func_80129144_ovl3(&g, p + 10, 1, text, 8, offsetY, flags);
    text = menu_key_text(func_801293F4_ovl3(info->unk0));
    func_80129144_ovl3(&g, p + 7, 1, text, 8, offsetY, flags);
    text = (info->unk2 != 0) ? menu_key_text(D_8014E1C4) : 0;
    func_80129144_ovl3(&g, p + 8, 1, text, 8, offsetY, flags | 0x402);
    text = (info->unk1 != 0) ? menu_key_text(D_8014E1C4) : 0;
    func_80129144_ovl3(&g, p + 9, 1, text, 8, offsetY, flags | 0x102);
    *gfx = g;
}
#else
s32 func_800E83A0_ovl1(s32, s32);
Info *func_800E859C_ovl1(s32, s32);
void func_80129144_ovl3(s32 *, Pos *, s32, s32, s32, s32, s32);
s32 func_801293BC_ovl3(Info *);
s32 func_801293F4_ovl3(s32);

/* func_80129750_ovl3 - name: drawMoveRow2(gfx, part, index, offsetY, flags)
 *
 * As func_80129438_ovl3 for row index of the lists D_8010642C and D_80106678 (inferred: another list of moves).
 */
void func_80129750_ovl3(s32 *arg0, Part *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 g;
    Pos *p;
    Info *info;

    g = *arg0;
    p = arg1->unk68->unk4;
    info = func_800E859C_ovl1(-1, D_80106678[arg2]);
    func_80129144_ovl3(&g, p + 5, 1, D_8010642C[arg2] | 0x40000000, 0x18, arg3, arg4);
    func_80129144_ovl3(&g, p + 6, 1, func_800E83A0_ovl1(-1, D_80106678[arg2]), 0x100, arg3, arg4);
    func_80129144_ovl3(&g, p + 10, 1, func_801293BC_ovl3(info), 8, arg3, arg4);
    func_80129144_ovl3(&g, p + 7, 1, func_801293F4_ovl3(info->unk0), 8, arg3, arg4);
    func_80129144_ovl3(&g, p + 8, 1, (info->unk2 != 0) ? (s32)D_8014E1C4 : 0, 8, arg3, arg4 | 0x402);
    func_80129144_ovl3(&g, p + 9, 1, (info->unk1 != 0) ? (s32)D_8014E1C4 : 0, 8, arg3, arg4 | 0x102);
    *arg0 = g;
}
#endif
