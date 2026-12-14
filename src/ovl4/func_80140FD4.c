#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Wall {
    char pad0[0x26];
    u16 unk26;
    char pad28[0x4];
    SLOT_OF(struct Wall) unk2C;                 /* next */
} Wall;
typedef struct Seg {
    Wall *first;
    Wall *last;
} Seg;
typedef struct Place {
    Vec3 pos;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Place;                                /* 0x1C */
typedef struct Item {
    s32 unk0;
    s32 unk4;                           /* kind, 0x19 = ladder */
    s32 unk8;                           /* holder */
    s32 unkC;                           /* last holder */
    char pad10[0x10];
    u16 unk20;
    char pad22[0x22];
    Place unk44;                        /* position */
    Place unk60;                        /* speed */
    Place unk7C;                        /* acceleration */
    char pad98[0x10];
    Vec3 unkA8;
} Item;                                 /* 0xB4 */
typedef struct Model {
    u8 unk0;
    s8 unk1;                            /* number of points */
    char pad2[0x2A];
    Vec3 unk2C[8];
} Model;                                /* 0x8C */
extern Model D_800A9C70[];
extern Seg *D_80147BB4[];
extern Seg *D_80147BC4[];
extern Seg *D_80147BD4[];
extern Seg *D_80147BE4[];
extern Seg *D_80147BF4[];
extern Seg *D_80147C04[];
extern Seg *D_80147C14[];
extern Seg *D_80147C24[];
extern Item D_8016AE10[];
f32 func_8012DDD8(f32, f32, Seg ***);
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
Vec3 *func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 and func_8012F050 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
s32 func_8012F050(Vec3 *, Vec3 *, Wall *, Vec3 *, f32 *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801445F8 */
s32 func_801445F8(s32, s32, s32);
#endif

/* stops a moving item at the walls and the ground: *move is the correction of its position */
void func_80140FD4(s32 index, Vec3 *move) {
    Wall *hit[3];
    Vec3 normal;
    Vec3 cur;
    Vec3 pts[9];
    Vec3 from;
    Seg **list;
    Item *item = &D_8016AE10[index];
    s32 count;
    s32 ground;
    f32 div;
    s32 mode;
    s32 i;
    s32 j;
    s32 k;
    Seg **p;
    Seg *seg;
    Wall *wall;

    count = D_800A9C70[index].unk1;
    for (i = 0; i < count; i++) {
        pts[i] = D_800A9C70[index].unk2C[i];
        pts[i].x = -pts[i].x;
        func_8012EE14(&pts[i], &item->unk60.pos, &pts[i]);
    }
    pts[count] = item->unk44.pos;
    func_8012EE14(&pts[count], &item->unk60.pos, &pts[count]);
    if (item->unk20 & 0x30) {
        from = item->unkA8;
    } else {
        from = item->unk44.pos;
    }
    func_8012DDD8(from.x, from.z, &list);
    ground = 0;
    if (item->unk4 == 0x19) {
        mode = 3;
        if (list == D_80147BB4) {
            list = D_80147BF4;
        }
        if (list == D_80147BC4) {
            list = D_80147C04;
        }
        if (list == D_80147BD4) {
            list = D_80147C14;
        }
        if (list == D_80147BE4) {
            list = D_80147C24;
        }
    } else {
        mode = 1;
    }
    if (list != NULL) {
        for (i = 0; i < count + 1; i++) {
            cur = pts[i];
            for (j = 0; j < 3; j++) {
                hit[j] = NULL;
                for (p = list; (seg = *p) != NULL; p++) {
                    for (wall = seg->first;; wall = SLOT_PTR(struct Wall, wall->unk2C)) {
                        if (func_8012F050(&from, &cur, wall, &normal, NULL, mode)) {
                            hit[j] = wall;
                            func_8012EE14(&cur, &normal, &cur);
                            break;
                        }
                        if (wall == seg->last) {
                            break;
                        }
                    }
                    if (hit[j] != NULL) {
                        break;
                    }
                }
                if (hit[j] == NULL) {
                    break;
                }
                ground += hit[j]->unk26 & 1;
            }
            if (hit[0] != NULL) {
                func_8012ECA0(&pts[i], &cur, &normal);
                for (k = i; k < count + 1; k++) {
                    func_8012EE14(&pts[k], &normal, &pts[k]);
                }
            }
        }
    }
    func_8012ECA0(&item->unk44.pos, &pts[count], move);
    if (item->unk4 != 0x19 && (item->unk20 & 4)) {
        if (ground == 0) {
            item->unk20 = 8;
        }
    } else if (ground != 0) {
        if (item->unk20 & 0x400) {
            if (!(item->unk20 & 0x800) && !((item->unk20 & 0x100) && (item->unk20 & 0x40))) {
                func_801445F8(item->unkC, index, 2);
            }
            item->unk20 |= 0x800;
            item->unk60.pos.y = -10.0f;
        } else {
            item->unk20 |= 0x400;
            item->unk60.pos.x *= 1.0 / 3;
            item->unk60.pos.z *= 1.0 / 3;
            if (item->unk4 == 0x19) {
                div = 10.0f;
            } else {
                div = 5.0f;
            }
            item->unk60.pos.y = func_8012E0F0(item->unk60.pos.y / div);
            item->unk7C.pos.y = -1.75f;
            func_801445F8(item->unkC, index, 2);
        }
    }
}
