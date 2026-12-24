#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type of func_8011CE80_ovl3's x and y there. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
} Obj;
#endif

typedef struct {
    u16 unk0;
    u8 unk2[2];
    u8 unk4[2];
    u16 unk6;
} Team;

#ifdef TARGET_PC
/* PC: a text's entry is port_decls.h's TextSlot, which func_8011CE80_ovl3 takes there. */
typedef TextSlot Tex;
#else
typedef struct Tex Tex;
#endif

void func_8000A3B8(Gfx **);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(s32);
#endif
u8 *func_8000A830(s32, s32);
u8 *func_8000A888(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
Tex *func_800DF3BC_ovl1(u8 *, s32);
#endif
u8 *func_8011298C_ovl3(u8 *, u8 *);
void func_8011BD60_ovl3(Gfx *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CE80_ovl3 */
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif
void func_8012060C_ovl3(Gfx **, Pos *, Range *, Team *, s32);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);

/* func_8012073C_ovl3 - name: drawTeamLine(gfx, part, points, team, dy, number, background)
 *
 * Draws a team's line (inferred): a background (picture 0x4593, or 0x4C when background is not 0; none when it is
 * below 0), the line's texts (func_8012060C_ovl3) and the team's name: the two wrestlers' names joined
 * (func_8011298C_ovl3) when it has a second wrestler, else the first one's.
 */
void func_8012073C_ovl3(Gfx **arg0, Obj *arg1, Pos *arg2, Team *arg3, s32 arg4, s32 arg5, s32 arg6) {
    Range x;
    Range y;
    Gfx *g;
    Tex *tex;
    u8 *name;
    s32 id;

    g = *arg0;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    y.min = arg2[0].y + arg4;
    y.max = arg2[9].y + arg4;
    if (arg6 >= 0) {
        func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
        x.min = arg2[0].x;
        x.max = arg2[9].x;
        id = 0x4593;
        if (arg6 != 0) {
            id = 0x4C;
        }
        func_80122D88_ovl3(&g, id, &x, &y);
        GW(g++, 0xE7000000, 0);
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
    }
    func_8000A3B8(&g);
    func_8012060C_ovl3(&g, arg2, &y, arg3, arg5);
    if (arg3->unk2[1] != 0) {
        name = func_8011298C_ovl3(func_8000A888(func_8000AE38(arg3->unk2[0]), arg3->unk4[0]),
                                  func_8000A888(func_8000AE38(arg3->unk2[1]), arg3->unk4[1]));
    } else {
        name = func_8000A830(func_8000AE38(arg3->unk2[0]), arg3->unk4[0]);
    }
#ifdef TARGET_PC
    /* PC: the name goes to func_800DF3BC_ovl1 as a text's key (port_decls.h, MenuKey). */
    tex = func_800DF3BC_ovl1(menu_key_text(name), 0x30);
#else
    tex = func_800DF3BC_ovl1(name, 0x30);
#endif
    if (tex != NULL) {
        x.min = arg2[3].x;
        x.max = arg2[5].x;
        func_8011CE80_ovl3(&g, tex, &x, &y, 0, 0x60);
    }
    *arg0 = g;
}
