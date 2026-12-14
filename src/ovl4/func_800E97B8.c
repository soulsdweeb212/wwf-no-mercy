#include "common.h"

typedef struct Obj {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0x24 - 0x1C];
    s32 unk24;
    u8 pad28[0x80 - 0x28];
    u16 flags80;
    u8 pad82[0x84 - 0x82];
    u16 flags84;
    u8 pad86[0x8A - 0x86];
    u16 unk8A;
    u16 unk8C;
    u8 pad8E[0xA2 - 0x8E];
    s16 unkA2;
    u8 padA4[0xB4 - 0xA4];
    s16 unkB4;
    u8 padB6[0xBE - 0xB6];
    s16 unkBE;
    u8 padC0[0xCA - 0xC0];
    s16 unkCA;
    u8 padCC[0xE5 - 0xCC];
    u8 unkE5;
    u8 padE6[0x10C - 0xE6];
    s32 unk10C;
} Obj;
typedef struct Other {
    u8 pad[0x14];
    s32 unk14;
} Other;
typedef struct Task {
    u8 pad0[0x2C];
    SLOT_OF(Obj) obj;
    SLOT_OF(Other) other;
    u8 pad34[4];
    s32 unk38;
} Task;
typedef struct Pair {
    s16 limit;
    s16 chance;
} Pair;
extern Pair D_80145048[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_80112074 */
void func_800EB6D4(Obj *, s32);
s32 func_80112074(s32, Obj *);
#endif
s16 func_8011241C(Obj *, Other *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801227A4 and func_8012C928 */
s32 func_801227A4(s32, s32, Obj *, s32);
void func_8012C928(Obj *, f32, s32, s32);
#endif
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_8012FFF0 */
void func_8012F848(Obj *, s32, s32);
void func_8012FFF0(Obj *);
#endif
void func_80130180(Obj *);
void func_8013026C(Obj *, s32);

void func_800E97B8(Task *arg0) {
    Obj *obj = SLOT_PTR(Obj, arg0->obj);
    s32 anim;
    s32 i;
    s32 t;
    s16 v;

    obj->flags80 |= 9;
    switch (obj->state) {
    case 0:
        obj->unkCA += func_80112074(SLOT_PTR(void, arg0->unk38), obj);
        t = obj->unkE5 + 1;
        obj->unkE5 = t;
        func_8013026C(obj, t);
        obj->state++;
        break;
    case 1:
        if ((obj->flags80 & 0x10) && SLOT_PTR(Other, arg0->other)->unk14 == 0x61 && (s8)obj->unkE5 < 5) {
            i = 0;
            while (1) {
                s32 limit = D_80145048[i].limit;
                if (limit >= obj->unkCA) {
                    break;
                }
                i++;
            }
            if (func_8012E040(D_80145048[i].chance)) {
                obj->flags84 |= 1;
            }
        }
        if (!(obj->flags84 & 1)) {
            obj->unkCA = 0;
            obj->unkE5 = 0;
        }
        if (obj->flags80 & 0x10) {
            if (obj->flags84 & 1) {
                if (obj->unk8A & 1) {
                    anim = 0x2FD3;
                } else {
                    anim = 0x2FBA;
                }
            } else {
                if (obj->unk8A & 1) {
                    anim = 0x2FC5;
                } else {
                    anim = 0x2FAC;
                }
            }
            anim += func_8012E0DC(func_8012E294(obj->unk10C, obj->unk24)) > 0x400;
        } else {
            v = obj->unkBE;
            if (v > 30) {
                anim = 2;
            } else {
                anim = v > 10;
            }
            if (obj->unk8A & 1) {
                anim += 0x3268;
            } else {
                anim += 0x3265;
            }
        }
        func_8012F848(obj, anim, 6);
        func_80130180(obj);
        obj->state++;
        break;
    case 2:
        func_8012C928(obj, 4.0f, 0, 0xFFFFE);
        if (obj->unkA2 <= 0) {
            func_8012FFF0(obj);
            func_800EB6D4(obj, 0x31);
            obj->state = 1;
            if (!(obj->flags84 & 1)) {
                if (!func_801227A4(SLOT_PTR(void, arg0->unk38), SLOT_PTR(void, arg0->unk38), obj, 1)) {
                    if (obj->unk8C & 0x4000) {
                        obj->unkB4 = func_8011241C(obj, SLOT_PTR(Other, arg0->other), 0);
                    } else {
                        obj->unkB4 -= 15;
                    }
                }
            }
        }
        break;
    }
}
