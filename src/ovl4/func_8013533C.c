#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Vec3s { s16 x, y, z; } Vec3s;
typedef struct Wall {
    Vec3s unk0[4];
    Vec3 unk18;
    s16 unk24;
    u16 unk26;
    u16 unk28;
    s16 pad2A;
    SLOT_OF(struct Wall) unk2C;
} Wall;                         /* 0x30 */
typedef struct Man {
    char pad0[0x60];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    char pad84[0x2E];
    s16 unkB2;
    char padB4[0x48];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x16C];
    s32 unk298;
    char pad29C[0xAC];
    SLOT_OF(Wall) unk348;
} Man;

void func_800EBB28(Man *, Vec3 *, Vec3 *, s32);
void func_800EBBB4(Man *);
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E1B4(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
Vec3 *func_8012EC5C(Vec3s *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 */
s32 func_8012ED34(f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
Vec3 *func_8012EE4C(Vec3 *, f32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F000 */
f32 func_8012F000(Vec3 *, Vec3 *, Vec3 *);
#endif

void func_8013533C(Man *man, Man *other) {
    Vec3 off;
    Vec3 pos;
    Vec3 corner;
    f32 dist;
    f32 diff;
    s32 side;

    dist = func_8012F000(func_8012EC5C(&SLOT_PTR(Wall, man->unk348)->unk0[0], &corner), &SLOT_PTR(Wall, man->unk348)->unk18, &man->unk120);
    func_8012EE4C(&SLOT_PTR(Wall, man->unk348)->unk18, 60.0f, &off);
    func_8012EE4C(&off, 1.0 - dist * (1.0 / 60), &off);
    func_8012EE14(&man->unk120, &off, &pos);
    func_800EBBB4(man);
    pos.y = man->unkFC.y;
    if (other->unk82 & 0x400) {
#ifdef TARGET_PC
        /* PC: the N64's statement; with the handle macros it needs more than one line. */
        side = func_8012E1B4(func_8012E13C(func_8012ED34(SLOT_PTR(Wall, man->unk348)->unk18.x,
                                                         SLOT_PTR(Wall, man->unk348)->unk18.z), 0x800));
#else
        side = func_8012E1B4(func_8012E13C(func_8012ED34(man->unk348->unk18.x, man->unk348->unk18.z), 0x800));
#endif
        if (other->unk60 == side && other->unk120.y < 400.0) {
            if (side & 1) {
                diff = other->unk120.z - man->unk120.z;
            } else {
                diff = other->unk120.x - man->unk120.x;
            }
            if (func_8012E0F0(diff) < 25.0) {
                if (side & 1) {
                    if (diff < 0.0) {
                        pos.z += diff + 25.0;
                    } else {
                        pos.z -= 25.0 - diff;
                    }
                } else {
                    if (diff < 0.0) {
                        pos.x += diff + 25.0;
                    } else {
                        pos.x -= 25.0 - diff;
                    }
                }
                if (side & 1) {
                    if (func_8012E0F0(pos.z) > 185.0) {
                        if (pos.z < 0.0) {
                            pos.z += 50.0;
                        } else {
                            pos.z -= 50.0;
                        }
                    }
                } else {
                    if (func_8012E0F0(pos.x) > 185.0) {
                        if (pos.x < 0.0) {
                            pos.x += 50.0;
                        } else {
                            pos.x -= 50.0;
                        }
                    }
                }
            }
        }
    }
    func_800EBB28(man, &man->unkFC, &pos, 6);
#ifdef TARGET_PC
    /* PC: the N64's statement; with the handle macros it needs more than one line. */
    man->unk298 = func_8012E294(func_8012E13C(func_8012ED34(SLOT_PTR(Wall, man->unk348)->unk18.x,
                                                            SLOT_PTR(Wall, man->unk348)->unk18.z), 0x800),
                                man->unk10C) / 6;
#else
    man->unk298 = func_8012E294(func_8012E13C(func_8012ED34(man->unk348->unk18.x, man->unk348->unk18.z), 0x800), man->unk10C) / 6;
#endif
    man->unkB2 = 6;
}
