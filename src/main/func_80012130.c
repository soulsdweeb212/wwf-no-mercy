#include "common.h"

typedef f32 Mtx4[4][4];

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct Place_80012130 {
    f32 x, y, z;
    s32 angle;
} Place;

/* One body part of a wrestler, 0x7C bytes. */
typedef struct {
    Vec3 rot;
    Vec3 pos;
    u8 pad18[0x30];
    Vec3 pointA; /* in the part's own coordinates */
    Vec3 worldA;
    Vec3 pointB;
    Vec3 worldB;
    f32 yaw;
} Part;

/* The animation stream of a wrestler. */
#ifdef TARGET_PC
/* PC: port_decls.h declares the record, whose addresses take 8 bytes each. */
typedef AnimChannel Stream;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    s16 anim;
    s16 frame;
    u8 pad8[0x10];
    Mtx4 mtx;
    u8 pad58[0x68];
} Stream;
#endif

#ifdef TARGET_PC
typedef SceneNode Model; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct Model {
    struct Model *parent;
    u8 pad4[0x18];
    Mtx4 local;
    Mtx4 world;
    u8 pad9C[0x40];
} Model;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(Mtx4, Mtx4, Mtx4);
#endif
void func_80002268(Model *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(Mtx4, f32, f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FD4, func_80011A54 and func_80012A8C */
void func_80010FD4(Mtx4, f32);
s16 func_80011A54(s16);
void func_80012A8C(s16, s16);
#endif
void func_80012B24(s16);
void func_80012BE0(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80012F48 */
void func_80012F48(s16, s16, s8);
#endif
void func_80013234(s16);
void func_800132D8(s16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80013860 */
void func_80013860(s16, s16);
#endif
void func_80013EB0(s16);
void func_80017160(s16, s32);
void func_80036140(Mtx4, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(Mtx4, f32, f32, f32, f32 *, f32 *, f32 *);
#endif
extern Stream D_80069F20[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern Model D_80091CC0[][28];
#endif
extern u16 D_8009FDE0;
extern Part D_800A1130[][23];
extern u16 D_800A9352;

/* Poses wrestler `man` at `frame` of animation `anim`, standing at pos and turned by pos->angle (rx / rz: extra turns
 * about the x and z axes). Same function as Revenge's poseEntityAtAnimFrame (func_80008CE8).
 * - Another animation, or frame 0 again, starts the stream over.
 * - A frame not decoded yet is decoded: the even frames and the last one by func_80013234, the others by func_800132D8.
 *   flags & 2 eases the first 5 frames of a new animation from the old pose. look (or NULL) turns part 5.
 * - flags & 1: after a new animation pos moves so that part 1 stays where it was (flags & 8: in y too).
 * - Then the root matrix, the world matrices and two world points of every part but 20 and 21 are set up.
 * The second Part pointer (`part`) has to be another variable than `b`. */
void func_80012130(s16 man, s16 anim, s16 frame, Place *pos, f32 *look, u8 flags, s32 rx, s32 rz) {
    Mtx4 m;
    Mtx4 mYaw;
    Mtx4 mTilt;
    Vec3 rot;
    Vec3 old;
    s16 stepped;
    s16 height;
    s16 moved;
    u32 i;
    Model *model;
    Part *b;
    Part *part;
    f32 *t;

    height = 0;
    if (man == D_8009FDE0 - 1) {
        height = D_800A9352;
    }
    moved = 0;
    stepped = 0;
    if (rx != 0) {
        rot.x = ((-rx + 0x1000) * 360 / 0x1000) % 0x1000;
    } else {
        rot.x = 0.0f;
    }
    if (rz != 0) {
        rot.z = ((rz + 0x1000) * 360 / 0x1000) % 0x1000;
    } else {
        rot.z = 0.0f;
    }
    rot.y = -(f32)((pos->angle + 0x800) * 0.087890625);
    if (anim != D_80069F20[man].anim) {
        D_80069F20[man].frame = -1;
        frame = 0;
        func_80017160(man, 0);
    }
    if (frame == 0 && D_80069F20[man].frame != 0) {
        D_80069F20[man].unk1 = anim == D_80069F20[man].anim;
        func_80012A8C(man, anim);
        func_80013EB0(man);
        D_80069F20[man].anim = anim;
        if (D_80069F20[man].unk0 == 0) {
            old.x = D_800A1130[man][1].worldA.x;
            old.y = D_800A1130[man][1].worldA.y;
            old.z = D_800A1130[man][1].worldA.z;
            moved = 1;
        }
    }
    if (frame != D_80069F20[man].frame) {
        D_80069F20[man].frame = frame;
        if (frame < func_80011A54(anim)) {
            if (!(frame & 1) || frame == func_80011A54(anim) - 1) {
                func_80013234(man);
                if (frame == func_80011A54(anim) - 2) {
                    func_80012B24(man);
                }
            } else {
                func_800132D8(man, 0);
            }
            if ((flags & 2) && D_80069F20[man].unk0 == 0 && frame < 5 && D_80069F20[man].unk1 == 0) {
                func_80012F48(man, frame, flags);
            }
            if (look != NULL) {
                D_800A1130[man][5].rot.x = look[0] + 180.0;
                D_800A1130[man][5].rot.y = look[1];
                D_800A1130[man][5].rot.z = 180.0f;
            }
            func_80012BE0(man);
            stepped = 1;
        }
    }
    if ((flags & 1) && moved) {
        model = &D_80091CC0[man][1];
        b = &D_800A1130[man][1];
        t = &b->worldA.x;
        func_80010FD4(mYaw, rot.y);
        func_80036140(mTilt, rot.x, 0.0f, rot.z);
        func_80001E08(mTilt, mYaw, m);
        func_80010FC4(m, D_800A1130[man][0].pos.x, D_800A1130[man][0].pos.y, D_800A1130[man][0].pos.z);
        func_80001E08(D_80069F20[man].mtx, m, model->parent->world);
        func_80001E08(model->local, model->parent->world, model->world);
        func_80038B20(model->world, b->pointA.x, b->pointA.y, b->pointA.z, t, &b->worldA.y, &b->worldA.z);
        *t = -*t;
        pos->x += old.x - b->worldA.x;
        pos->z += old.z - b->worldA.z;
        if (flags & 8) {
            pos->y += old.y - b->worldA.y;
        }
    }
    D_800A1130[man][0].pos.x = -pos->x;
    D_800A1130[man][0].pos.y = pos->y + height;
    D_800A1130[man][0].pos.z = pos->z;
    func_80010FD4(mYaw, rot.y);
    func_80036140(mTilt, rot.x, 0.0f, rot.z);
    func_80001E08(mTilt, mYaw, m);
    func_80010FC4(m, D_800A1130[man][0].pos.x, D_800A1130[man][0].pos.y, D_800A1130[man][0].pos.z);
    func_80001E08(D_80069F20[man].mtx, m, D_80091CC0[man][0].local);
    func_80002268(D_80091CC0[man]);
    D_800A1130[man][0].yaw = rot.y;
    for (i = 1; i < 23; i++) {
        if (i != 20 && i != 21) {
            model = &D_80091CC0[man][i];
            D_800A1130[man][i].yaw = D_800A1130[man][i].rot.y + rot.y;
            part = &D_800A1130[man][i];
            t = &part->worldA.x;
            func_80038B20(model->world, part->pointA.x, part->pointA.y, part->pointA.z, t, &part->worldA.y, &part->worldA.z);
            *t = -*t;
            t = &part->worldB.x;
            func_80038B20(model->world, part->pointB.x, part->pointB.y, part->pointB.z, t, &part->worldB.y, &part->worldB.z);
            *t = -*t;
        }
    }
    if (stepped) {
        func_80013860(man, frame + 1);
    }
    if (D_80069F20[man].unk0 != 0) {
        D_80069F20[man].unk0 = 0;
    }
}
