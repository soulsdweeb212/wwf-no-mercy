#include "common.h"

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 unkE;
} Team;

extern u8 D_8014E450[];
extern u8 D_8014E498[];
extern u8 D_8014E478[];
extern u8 D_8014E488[];
extern u8 D_8014E46C[];
extern u8 D_8014E460[];
extern u8 D_8014E448[];

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A888 and func_8011D5C8_ovl3. The cursor is a Gfx pointer (an s32 on the N64),
 * and each name's address goes in a key (port_decls.h, MenuKey). */
void func_8012B9E8_ovl3(Gfx **gfx, Pos *points, Team *team) {
    Range x;
    Range y;
    Gfx *g;
    u8 *tab;
    s32 n;
    s32 i;
    MenuKey name;

    g = *gfx;
    switch (team->unkE) {
    case 2:
        tab = D_8014E450;
        n = 4;
        break;
    case 1:
    case 7:
    case 14:
        tab = D_8014E498;
        n = 4;
        break;
    case 11:
        tab = D_8014E478;
        n = 4;
        break;
    case 12:
        tab = D_8014E488;
        n = 4;
        break;
    case 10:
        tab = D_8014E46C;
        n = 3;
        break;
    case 3:
    case 4:
    case 8:
    case 9:
    case 15:
    case 16:
        tab = D_8014E460;
        n = 3;
        break;
    default:
        tab = D_8014E448;
        n = 2;
        break;
    }
    for (i = 0; i < n; tab += 4, i++) {
        x.min = points[tab[0]].x;
        x.max = points[tab[1]].x;
        y.min = points[tab[2]].y;
        y.max = points[tab[3]].y;
        name = menu_key_text(func_8000A888(team->unk2[i], team->unkA[i] & 3));
        func_8011D5C8_ovl3(&g, name, 0x30, &x, &y, 0x8000, 0x60);
    }
    *gfx = g;
}
#else
u8 *func_8000A888(s32, s32);
void func_8011D5C8_ovl3(s32 *, u8 *, s32, Range *, Range *, s32, s32);

/* func_8012B9E8_ovl3 - name: drawCardMatchNames(gfx, box, match)
 *
 * Draws the names of a match's wrestlers (func_8000A888 of +2[i] and +0xA[i] & 3), two to four by the kind of match
 * +0xE, each in the box's cell that the kind's table of four point numbers gives (D_8014E448 to D_8014E498).
 */
void func_8012B9E8_ovl3(s32 *arg0, Pos *arg1, Team *arg2) {
    Range x;
    Range y;
    s32 g;
    u8 *tab;
    s32 n;
    s32 i;

    g = *arg0;
    switch (arg2->unkE) {
    case 2:
        tab = D_8014E450;
        n = 4;
        break;
    case 1:
    case 7:
    case 14:
        tab = D_8014E498;
        n = 4;
        break;
    case 11:
        tab = D_8014E478;
        n = 4;
        break;
    case 12:
        tab = D_8014E488;
        n = 4;
        break;
    case 10:
        tab = D_8014E46C;
        n = 3;
        break;
    case 3:
    case 4:
    case 8:
    case 9:
    case 15:
    case 16:
        tab = D_8014E460;
        n = 3;
        break;
    default:
        tab = D_8014E448;
        n = 2;
        break;
    }
    for (i = 0; i < n; tab += 4, i++) {
        x.min = arg1[tab[0]].x;
        x.max = arg1[tab[1]].x;
        y.min = arg1[tab[2]].y;
        y.max = arg1[tab[3]].y;
        func_8011D5C8_ovl3(&g, func_8000A888(arg2->unk2[i], arg2->unkA[i] & 3), 0x30, &x, &y, 0x8000, 0x60);
    }
    *arg0 = g;
}
#endif
