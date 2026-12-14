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
typedef struct Anim {
    char pad0[0x11];
    u8 unk11;
} Anim;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x44];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    char pad84[6];
    u16 unk8A;
    char pad8C[0x18];
    s16 unkA4;
    char padA6[0x56];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[4];
    Vec3 unk114[34];
    char pad2AC[0x9C];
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
extern u8 D_8016B598;

s32 func_8012D404(Wall *, Vec3 *, f32, f32 *);
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(s32, f32, Vec3 *);
#endif
s32 func_8012EC28(Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
Vec3 *func_8012EE4C(Vec3 *, f32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif

/* pushes a man out of the walls; returns the directions of the walls he touches */
u16 func_8012CB8C(Man *man, Man *partner, Man *third, f32 scale, Anim *anim, Vec3 *pts, Vec3 *point, u16 dirs, s32 parts, s32 move) {
    Vec3 min;
    Vec3 max;
    Vec3 pos;
    Vec3 half;
    Vec3 push;
    Vec3 push2;
    f32 dist;
    f32 best;
    f32 radius;
    s32 i;
    s32 bit;
    Seg **list;
    Seg **first;
    Seg *seg;
    Wall *wall;
    Wall *hit1;
    Wall *hit2;
    u16 hits;

    if (!(D_8016B598 & 0x10)) {
        return 0;
    }
    if ((man->unk82 & 2) && !(man->unk82 & 1)) {
        pos = man->unkFC;
        pos.y += 10.0;
        radius = 30.0f;
        if (man->unk8A & 0x800) {
            switch (man->unk60) {
            case 0:
            case 2:
                pos.x = man->unk114[1].x;
                break;
            case 1:
            case 3:
                pos.z = man->unk114[1].z;
                break;
            }
        }
    } else if (man->unk82 & 0x400) {
        pos = man->unk114[1];
        radius = 30.0f;
    } else {
        min = man->unk114[1];
        max = man->unk114[1];
        bit = 4;
        if (parts & 2) {
            min.x -= 30.0;
            max.x += 30.0;
            min.y -= 30.0;
            max.y += 30.0;
            min.z -= 30.0;
            max.z += 30.0;
        }
        for (i = 2; i < 20; i++) {
            if (parts & bit) {
                if (man->unk114[i].x < min.x) {
                    min.x = man->unk114[i].x;
                }
                if (man->unk114[i].x > max.x) {
                    max.x = man->unk114[i].x;
                }
                if (man->unk114[i].y < min.y) {
                    min.y = man->unk114[i].y;
                }
                if (man->unk114[i].y > max.y) {
                    max.y = man->unk114[i].y;
                }
                if (man->unk114[i].z < min.z) {
                    min.z = man->unk114[i].z;
                }
                if (man->unk114[i].z > max.z) {
                    max.z = man->unk114[i].z;
                }
            }
            bit <<= 1;
        }
        pos.x = (min.x + max.x) * 0.5;
        pos.y = (min.y + max.y) * 0.5;
        pos.z = (min.z + max.z) * 0.5;
        half.x = (max.x - min.x) * 0.5;
        half.y = (max.y - min.y) * 0.5;
        half.z = (max.z - min.z) * 0.5;
        radius = half.z;
        if (radius < half.x) {
            radius = half.x;
        }
        if (man->unk82 & 0x340) {
            radius = 30.0f;
        }
        if (man->unk14 == 0x49 && man->unk18 == 1) {
            radius = 30.0f;
        }
        pos.y = man->unkFC.y + 10.0;
    }
    if (SLOT_PTR(Seg *, man->unk350) != NULL) {
        list = SLOT_PTR(Seg *, man->unk350);
    } else if (man->unk82 & 1) {
        list = D_80146BF0;
    } else if (man->unk82 & 2) {
        list = D_8014D390[man->unk60];
    } else if (man->unk82 & 4) {
        s32 area;
        if (D_80159628 < 10) {
            area = 0;
        } else {
            area = D_80159628 - 9;
        }
        list = D_8014D290[area][func_8012EC28(&man->unk114[1])];
    } else if (man->unk82 & 0x40) {
        list = D_80147E20;
    } else if (man->unk82 & 0x80) {
        list = D_8014BC8C;
    } else if (man->unk82 & 0x100) {
        list = D_8014B704;
    } else if (man->unk82 & 0x400) {
        list = D_8014D3A0[func_8012EC28(&man->unk114[1])];
    } else {
        list = D_8014C500;
    }
    hits = 0;
    hit1 = NULL;
    hit2 = NULL;
    push.x = 0.0f;
    push.y = 0.0f;
    push.z = 0.0f;
    first = list;
    seg = *list;
    best = 10000.0f;
    while (seg != NULL) {
        wall = seg->first;
        while (1) {
            if (func_8012D404(wall, &pos, radius, &dist) && dist < best) {
                best = dist;
                hit1 = wall;
            }
            if (wall == seg->last) {
                break;
            }
            wall = SLOT_PTR(struct Wall, wall->unk2C);
        }
        list++;
        seg = *list;
    }
    if (hit1 != NULL) {
        hits |= hit1->unk26 & 0xF00;
        func_8012EE4C(&hit1->unk18, best, &push);
        func_8012EE14(&pos, &push, &pos);
        list = first;
        seg = *list;
        best = 10000.0f;
        while (seg != NULL) {
            wall = seg->first;
            while (1) {
                if (wall != hit1 && func_8012D404(wall, &pos, radius, &dist) && dist < best) {
                    best = dist;
                    hit2 = wall;
                }
                if (wall == seg->last) {
                    break;
                }
                wall = SLOT_PTR(struct Wall, wall->unk2C);
            }
            list++;
            seg = *list;
        }
        if (hit2 != NULL) {
            hits |= hit2->unk26 & 0xF00;
            func_8012EE4C(&hit2->unk18, best, &push2);
            func_8012EE14(&push, &push2, &push);
        }
    }
    if (move) {
        if (dirs == 0) {
            dirs = 0xF00;
        }
        if (hits == 0 && hit1 != NULL) {
            push.x /= scale;
            push.z /= scale;
            hits = 0xF00;
        } else {
            if (hits & dirs & 0x300) {
                push.x /= scale;
            } else {
                push.x = 0.0f;
            }
            if (hits & dirs & 0xC00) {
                push.z /= scale;
            } else {
                push.z = 0.0f;
            }
        }
        push.y /= scale;
        func_80131BD0(man, &push);
        if (anim == NULL || man->unkA4 <= anim->unk11) {
            if (partner != NULL) {
                func_80131BD0(partner, &push);
            }
            if (third != NULL) {
                func_80131BD0(third, &push);
            }
        }
        if (pts != NULL) {
            func_8012EE14(&pts[0], &push, &pts[0]);
            func_8012EE14(&pts[1], &push, &pts[1]);
            func_8012EE14(&pts[2], &push, &pts[2]);
        }
        if (point != NULL) {
            func_8012EE14(point, &push, point);
        }
    }
    if (hit1 != NULL) {
        if (hit2 == NULL) {
            man->unk348 = PTR_SLOT(hit1);
            man->unk34C = PTR_SLOT(hit1);
        } else {
            func_8012EAC4(man->unk10C, 1.0f, &push);
            if (func_8012E0F0(func_8012EF14(&push, &hit1->unk18)) >= func_8012E0F0(func_8012EF14(&push, &hit2->unk18))) {
                man->unk348 = PTR_SLOT(hit1);
                man->unk34C = PTR_SLOT(hit2);
            } else {
                man->unk348 = PTR_SLOT(hit2);
                man->unk34C = PTR_SLOT(hit1);
            }
        }
    }
    return hits;
}
