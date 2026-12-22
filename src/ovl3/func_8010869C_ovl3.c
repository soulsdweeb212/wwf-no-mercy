#include "common.h"

#ifdef TARGET_PC
/* PC: the entry, its look (a row of D_8014BA98) with its box's points, and its draw node are port_decls.h's
 * MenuEntry, MenuEntryStyle, MenuPoint and MenuDrawNode. */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
typedef MenuDrawNode Node;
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
    u16 unk8;
} Sub;

typedef struct {
    u8 pad0[0x68];
    Sub *unk68;
} Part;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 rgba[4];
} Vtx;

typedef struct {
    u8 pad0[0xE0];
    Vtx unkE0[4];
} Node;
#endif

typedef struct {
    s32 min;
    s32 max;
} Range;

void bzero(void *, s32);

void func_8010869C_ovl3(Part *arg0, Node *arg1) {
    Range x;
    Range y;
    Pos *pos;
    s32 i;

    pos = arg0->unk68->unk4;
    x.min = pos->x;
    x.max = pos->x;
    y.min = pos->y;
    y.max = pos->y;
    pos++;
    for (i = 1; i < arg0->unk68->unk8; i++, pos++) {
        if (pos->x < x.min) {
            x.min = pos->x;
        }
        if (x.max < pos->x) {
            x.max = pos->x;
        }
        if (pos->y < y.min) {
            y.min = pos->y;
        }
        if (y.max < pos->y) {
            y.max = pos->y;
        }
    }
    bzero(arg1->unkE0, sizeof(arg1->unkE0));
    arg1->unkE0[0].x = x.min;
    arg1->unkE0[2].x = x.min;
    arg1->unkE0[1].x = x.max;
    arg1->unkE0[3].x = x.max;
    arg1->unkE0[0].y = y.min;
    arg1->unkE0[1].y = y.min;
    arg1->unkE0[2].y = y.max;
    arg1->unkE0[3].y = y.max;
}
