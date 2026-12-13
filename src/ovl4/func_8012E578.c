#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    Vec3 d;                              /* b - a */
    Vec3 len;                            /* lengths in the planes yz, xz, xy */
    Vec3 ang;                            /* angles in the planes zy, xz, xy */
} Delta;                                 /* 0x24 */
typedef struct Body {
    Vec3 unk0;                           /* half axes */
    Vec3 unkC;                           /* centre */
    s32 unk18;                           /* angle */
} Body;                                  /* 0x1C */
typedef struct Man {
    char pad0[0x64];
    s32 unk64;
    char pad68[0x1A];
    u16 unk82;
    char pad84[0x90];
    Vec3 unk114[20];                     /* body parts */
} Man;

extern s8 D_8014DAB0[4];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
f32 func_8012EB34(Vec3 *, Vec3 *, Delta *);

void func_8012E578(Man *man, Body *body) {
    Delta d[8];
    Vec3 pos;
    Vec3 off;
    Vec3 pts[4];
    Delta *a;
    Delta *b;
    s32 i;
    s32 part1;
    s32 part2;
    f32 t;

    if (man->unk82 & 0x400) {
        for (i = 0; i < 4; i++) {
            pts[i] = man->unk114[D_8014DAB0[i]];
            switch (man->unk64) {
            case 0:
            case 2:
                t = pts[i].z;
                pts[i].z = pts[i].y;
                pts[i].y = t;
                break;
            case 1:
            case 3:
                t = pts[i].x;
                pts[i].x = pts[i].y;
                pts[i].y = t;
                break;
            }
        }
        func_8012EB34(&pts[0], &pts[3], &d[0]);
        func_8012EB34(&pts[1], &pts[2], &d[1]);
        body->unk18 = func_8012E13C(func_8012E294(d[0].ang.y, d[1].ang.y) / 2, d[1].ang.y);
        body->unk0.x = 36.0f;
        body->unk0.z = (d[0].len.y + d[1].len.y) * 0.25;
        body->unk0.y = 0.0f;
        if (body->unk0.z < 29.7) {
            body->unk0.z = 29.7f;
        }
        pos.x = (pts[1].x - pts[0].x) * 0.5 + pts[0].x;
        pos.z = (pts[1].z - pts[0].z) * 0.5 + pts[0].z;
        pos.y = 0.0f;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = body->unk0.z;
        func_8012E374(&pos, &off, body->unk18, &body->unkC);
        body->unkC.y = 0.0f;
    } else {
        func_8012EB34(&man->unk114[15], &man->unk114[5], &d[0]);
        func_8012EB34(&man->unk114[8], &man->unk114[5], &d[1]);
        func_8012EB34(&man->unk114[15], &man->unk114[1], &d[2]);
        func_8012EB34(&man->unk114[8], &man->unk114[1], &d[3]);
        func_8012EB34(&man->unk114[17], &man->unk114[15], &d[4]);
        func_8012EB34(&man->unk114[9], &man->unk114[8], &d[5]);
        func_8012EB34(&man->unk114[17], &man->unk114[5], &d[6]);
        func_8012EB34(&man->unk114[9], &man->unk114[5], &d[7]);
        if (d[0].len.y + d[1].len.y > d[2].len.y + d[3].len.y) {
            a = &d[0];
            b = &d[1];
            part1 = 15;
            part2 = 8;
        } else {
            a = &d[2];
            b = &d[3];
            part1 = 15;
            part2 = 8;
        }
        if (d[4].len.y + d[5].len.y > a->len.y + b->len.y) {
            a = &d[4];
            b = &d[5];
            part1 = 17;
            part2 = 9;
        }
        if (d[6].len.y + d[7].len.y > a->len.y + b->len.y) {
            a = &d[6];
            b = &d[7];
            part1 = 17;
            part2 = 9;
        }
        body->unk18 = func_8012E13C(func_8012E294(a->ang.y, b->ang.y) / 2, b->ang.y);
        body->unk0.x = 36.0f;
        body->unk0.z = (a->len.y + b->len.y) * 0.25;
        body->unk0.y = 0.0f;
        if (body->unk0.z < 29.7) {
            body->unk0.z = 29.7f;
        }
        pos.x = (man->unk114[part2].x - man->unk114[part1].x) * 0.5 + man->unk114[part1].x;
        pos.z = (man->unk114[part2].z - man->unk114[part1].z) * 0.5 + man->unk114[part1].z;
        pos.y = 0.0f;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = body->unk0.z;
        func_8012E374(&pos, &off, body->unk18, &body->unkC);
        body->unkC.y = 0.0f;
    }
}
