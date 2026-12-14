#include "common.h"

typedef struct Obj {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x60 - 0x18];
    s32 unk60;
    s32 unk64;
    u8 pad68[0xA2 - 0x68];
    s16 unkA2;
    u8 padA4[0xA6 - 0xA4];
    s16 unkA6;
    u8 padA8[0xE0 - 0xA8];
    s16 unkE0;
    u8 padE2[0xEE - 0xE2];
    u8 unkEE;
    u8 padEF[0x288 - 0xEF];
    u8 unk288[4];
} Obj;
typedef struct Task {
    u8 pad0[0x2C];
    SLOT_OF(Obj) obj;
    SLOT_OF(Obj) other;
} Task;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Obj *, s32);
#endif
s32 func_800EEA14(Obj *, s32);
void func_800EFFB8(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(Obj *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_8012C00C(Obj *, f32);
s32 func_8012C928(Obj *, f32, s32, s32);
void func_8012F848(Obj *, s32, s32);
void func_8012F980(Obj *, s32, s32);
void func_80131BD0(Obj *, void *);
#endif

u16 func_800EE768(Task *arg0, s32 input) {
    s32 dir;
    s32 base;
    Obj *o;
    Obj *o2;

    if (input & 0xF00) {
        o = SLOT_PTR(Obj, arg0->obj);
        if (o->unkEE & 4) {
            base = 0x320E;
        } else {
            base = 0x3207;
        }
        if (input & 0x100) {
            dir = 2;
        }
        if (input & 0x200) {
            dir = 3;
        }
        if (input & 0x800) {
            dir = 0;
        }
        if (input & 0x400) {
            dir = 1;
        }
        if (o->unk60 == 2) {
            if (dir >= 2) {
                dir ^= 1;
            }
        }
        switch (SLOT_PTR(Obj, arg0->obj)->unkA6) {
        case 0x3208 ... 0x320A:
        case 0x320E ... 0x3216:
            func_80131BD0(SLOT_PTR(Obj, arg0->obj), SLOT_PTR(Obj, arg0->obj)->unk288);
            func_8012C00C(SLOT_PTR(Obj, arg0->obj), 4.0f);
            func_800EFFB8(arg0, 1);
            o2 = SLOT_PTR(Obj, arg0->obj);
            if (o2->unkA2 > 0) {
                return func_8012C928(o2, 1.0f, 0, 2);
            }
            if (o2->unkA6 != base + dir) {
                o2->unkE0 = 0;
            }
            func_8012F980(SLOT_PTR(Obj, arg0->obj), base + dir, 0xE);
            break;
        }
        func_8012F848(SLOT_PTR(Obj, arg0->obj), func_800EEA14(SLOT_PTR(Obj, arg0->obj), dir), 0xE);
        func_80131BD0(SLOT_PTR(Obj, arg0->obj), SLOT_PTR(Obj, arg0->obj)->unk288);
        func_8012C00C(SLOT_PTR(Obj, arg0->obj), 4.0f);
        SLOT_PTR(Obj, arg0->obj)->unkE0 = 0;
        switch (SLOT_PTR(Obj, arg0->obj)->unkA6) {
        case 0x3207: case 0x3212: case 0x3213: case 0x3214: case 0x3215: case 0x3216:
            func_8011D05C(SLOT_PTR(Obj, arg0->obj), -5);
            break;
        case 0x3209: case 0x320A:
            func_8011D05C(SLOT_PTR(Obj, arg0->obj), -3);
            break;
        }
        if (SLOT_PTR(Obj, arg0->obj)->unkEE & 1) {
            func_8012F848(SLOT_PTR(Obj, arg0->obj), 0x323D, 0xE);
            func_800EB6D4(SLOT_PTR(Obj, arg0->obj), 0xC6);
        }
    } else {
        SLOT_PTR(Obj, arg0->obj)->unkE0 = 0;
        if (SLOT_PTR(Obj, arg0->obj)->unkA6 != 0x3204) {
            func_80131BD0(SLOT_PTR(Obj, arg0->obj), SLOT_PTR(Obj, arg0->obj)->unk288);
            func_8012C00C(SLOT_PTR(Obj, arg0->obj), 4.0f);
            if (SLOT_PTR(Obj, arg0->obj)->unkA2 <= 0) {
                func_8012F848(SLOT_PTR(Obj, arg0->obj), 0x3204, 0xE);
            }
            func_800EFFB8(arg0, 1);
        } else {
            if (SLOT_PTR(Obj, arg0->obj)->unkA2 == 1) {
                func_8011D05C(SLOT_PTR(Obj, arg0->obj), -2);
            }
            if (SLOT_PTR(Obj, arg0->obj)->unkEE & 1) {
                func_8012F848(SLOT_PTR(Obj, arg0->obj), 0x323D, 0xE);
                func_800EB6D4(SLOT_PTR(Obj, arg0->obj), 0xC6);
            } else {
                if (SLOT_PTR(Obj, arg0->other)->unk14 == 0x6E && SLOT_PTR(Obj, arg0->obj)->unk64 == SLOT_PTR(Obj, arg0->other)->unk64) {
                    func_8012C00C(SLOT_PTR(Obj, arg0->obj), 6.0f);
                }
                func_800EFFB8(arg0, 0);
            }
        }
    }
    o2 = SLOT_PTR(Obj, arg0->obj);
    return func_8012C928(o2, 1.0f, 0, 2);
}
