#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 x, y, z; } Vec3s;
typedef struct Wall {
    Vec3s v[4];
    Vec3 unk18;
    s16 unk24;
    u16 unk26;
    u16 unk28;
    s16 pad2A;
    SLOT_OF(struct Wall) unk2C;
} Wall;                                  /* 0x30 */
typedef struct { Wall *first; Wall *last; } Seg;
typedef struct Man {
    char pad0[0x60];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    char pad84[6];
    u16 unk8A;
    char pad8C[0x70];
    Vec3 unkFC;
    char pad108[0x18];
    Vec3 unk120;
    char pad12C[0x21C];
    SLOT_OF(Wall) unk348;
    SLOT_OF(Wall) unk34C;
    SLOT_OF(Seg *) unk350;
    SLOT_OF(Wall) unk354;
} Man;                                   /* 0x358 */

extern Seg *D_80146BF0[];
extern Seg *D_80147E20[];
extern Seg *D_8014B704[];
extern Seg *D_8014BC8C[];
extern Seg *D_8014C500[];
extern Seg **D_8014D290[][4];
extern Seg **D_8014D390[4];
extern Seg **D_8014D3A0[4];
extern s32 D_80159628;
s32 func_8012EC28(Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 and func_8012F050 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
s32 func_8012F050(Vec3 *, Vec3 *, Wall *, Vec3 *, f32 *, s32);
#endif

s32 func_8012D58C(Man *man, Vec3 *move) {
    Vec3 from;
    Vec3 to;
    Seg **list;
    Seg *seg;
    Wall *wall;
    Wall *hit;

    if (man->unk82 & 2) {
        from = man->unkFC;
        from.y += 10.0;
        if (man->unk8A & 0x800) {
            switch (man->unk60) {
            case 0:
            case 2:
                from.x = man->unk120.x;
                break;
            case 1:
            case 3:
                from.z = man->unk120.z;
                break;
            }
        }
    } else {
        from = man->unk120;
        from.y = man->unkFC.y + 10.0;
    }
    func_8012EE14(&from, move, &to);
    if (SLOT_PTR(Seg *, man->unk350) != NULL) {
        list = SLOT_PTR(Seg *, man->unk350);
    } else if (man->unk82 & 1) {
        list = D_80146BF0;
    } else if (man->unk82 & 2) {
        list = D_8014D390[man->unk60];
    } else if (man->unk82 & 4) {
        s32 i;
        if (D_80159628 < 10) {
            i = 0;
        } else {
            i = D_80159628 - 9;
        }
        list = D_8014D290[i][func_8012EC28(&man->unk120)];
    } else if (man->unk82 & 0x40) {
        list = D_80147E20;
    } else if (man->unk82 & 0x80) {
        list = D_8014BC8C;
    } else if (man->unk82 & 0x100) {
        list = D_8014B704;
    } else if (man->unk82 & 0x400) {
        list = D_8014D3A0[man->unk60];
    } else {
        list = D_8014C500;
    }
    seg = *list;
    hit = NULL;
    while (seg != NULL) {
        wall = seg->first;
        while (1) {
            if (func_8012F050(&from, &to, wall, NULL, NULL, 0)) {
                hit = wall;
                break;
            }
            if (wall == seg->last) {
                break;
            }
            wall = SLOT_PTR(struct Wall, wall->unk2C);
        }
        if (hit != NULL) {
            break;
        }
        list++;
        seg = *list;
    }
    if (hit != NULL) {
        man->unk348 = PTR_SLOT(hit);
        man->unk34C = PTR_SLOT(hit);
        return hit->unk26 & 0xF00;
    }
    return 0;
}
