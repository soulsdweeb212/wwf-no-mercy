#include "common.h"

typedef struct Obj {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0x24 - 0x1C];
    s32 unk24;
    u8 pad28[0x3C - 0x28];
    s32 unk3C;
    u8 pad40[0x8A - 0x40];
    u16 unk8A;
    u8 pad8C[0xB2 - 0x8C];
    s16 unkB2;
} Obj;
typedef struct Task {
    u8 pad0[0x20];
    u16 unk20;
    u8 pad22[0x2C - 0x22];
    SLOT_OF(Obj) obj;
} Task;
typedef struct Entry {
    u16 flags;
    u8 pad[0xB4 - 2];
} Entry;
#ifdef TARGET_PC
/* PC: D_8016AE30 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE30 ((Entry *)(D_8016AE10 + 0x20))
#else
extern Entry D_8016AE30[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
void func_800EB6D4(Obj *, s32);
void func_800EBA84(Obj *, s32, s32, s32);
#endif
s32 func_800ED9C4(void);
s32 func_8012A400(Obj *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C00C(Obj *, f32);
s32 func_8012C928(Obj *, f32, s32, s32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Obj *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);

void func_800E8A70(Task *arg0) {
    Obj *o = SLOT_PTR(Obj, arg0->obj);
    s16 v;

    if (o->state < 5) {
        o->unk8A |= 0x100;
        func_8012C00C(o, 4.0f);
        func_8012C928(o, 1.0f, 0, 2);
    } else if (func_8012A400(o)) {
        return;
    }
    switch (o->state) {
    case 0:
        func_8012F848(o, func_80130364(arg0, 2, 0), 3);
        o->unkB2 = 0;
        o->state++;
        break;
    case 1:
        func_800EBA84(o, o->unk24, 0x155, 0x200);
        v = ++o->unkB2;
        if (v >= 5) {
            if (v >= 100) {
                o->unkB2 = 100;
            }
            if (!(arg0->unk20 & 0x10) || func_800ED9C4()) {
                func_8012F848(o, func_80130364(arg0, 1, 0), 3);
                o->unkB2 = 100;
                o->state++;
            }
        }
        break;
    case 2:
        func_800EBA84(o, o->unk24, 0x155, 0x200);
        if (++o->unkB2 >= 0x6A) {
            func_800EB6D4(o, 1);
        }
        break;
    case 3:
        o->unk8A &= ~0x100;
        func_8012F848(o, 0x2F49, 3);
        o->state++;
        break;
    case 4:
        o->unk8A &= ~0x100;
        func_8012F660(arg0, 0x47);
        break;
    case 5:
        func_8012F848(o, 0x32BE, 6);
        o->unkB2 = 0;
        o->state++;
        break;
    case 6:
        v = ++o->unkB2;
        if (v >= 5) {
            if (v >= 100) {
                o->unkB2 = 100;
            }
            if (!(arg0->unk20 & 0x10) || func_800ED9C4() || (D_8016AE30[o->unk3C].flags & 0x4000)) {
                func_8012F848(o, 0x32BD, 6);
                o->unkB2 = 100;
                o->state++;
            }
        }
        break;
    case 7:
        if (++o->unkB2 >= 0x6A) {
            func_800EB6D4(o, 0xB1);
        }
        break;
    }
}
