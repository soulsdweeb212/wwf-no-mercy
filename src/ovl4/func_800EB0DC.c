#include "common.h"

typedef struct Obj {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0x84 - 0x1C];
    u16 flags84;
    u8 pad86[0x9E - 0x86];
    s16 unk9E;
    u8 padA0[0xD0 - 0xA0];
    s16 timer;
    u8 padD2[0x10C - 0xD2];
    s32 unk10C;
    u8 pad110[0x288 - 0x110];
#ifdef TARGET_PC
    f32 unk288[(0x350 - 0x288) / 4]; /* PC: func_8012EAC4 writes floats here, and port_decls.h declares it so. */
#else
    u8 unk288[0x350 - 0x288];
#endif
    SLOT_OF(void) unk350;
} Obj;
typedef struct Task {
    u8 pad0[0x2C];
    SLOT_OF(Obj) obj;
} Task;
extern s32 D_80159628;
extern u8 D_80147408[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Obj *, void *);
#endif
void func_800159FC(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 */
void func_800EBA84(Obj *, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Obj *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012EAC4 */
void func_8012EAC4(s32, f32, void *);
void func_8012C928(Obj *, f32, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Obj *, s32, s32);
#endif
s32 func_8012F660(Task *, s32);

void func_800EB0DC(Task *arg0) {
    switch (SLOT_PTR(Obj, arg0->obj)->state) {
    case 0:
        func_80131BD0(SLOT_PTR(Obj, arg0->obj), SLOT_PTR(Obj, arg0->obj)->unk288);
        if (--SLOT_PTR(Obj, arg0->obj)->timer < 0) {
            func_800159FC(SLOT_PTR(Obj, arg0->obj)->unk9E, 0);
        }
        if ((SLOT_PTR(Obj, arg0->obj)->flags84 & 1) && D_80159628 < 10) {
            func_800EBA84(SLOT_PTR(Obj, arg0->obj), 0, 0x38, 0);
            func_8012EAC4(SLOT_PTR(Obj, arg0->obj)->unk10C, func_80131C40(SLOT_PTR(void, arg0->obj), 8), SLOT_PTR(Obj, arg0->obj)->unk288);
            SLOT_PTR(Obj, arg0->obj)->unk350 = PTR_SLOT(D_80147408);
            func_8012C928(SLOT_PTR(Obj, arg0->obj), 1.0f, 0, 2);
        }
        break;
    case 1:
        func_8012F848(SLOT_PTR(Obj, arg0->obj), func_80130364(arg0, 5, 0), 0);
        func_80131BD0(SLOT_PTR(Obj, arg0->obj), SLOT_PTR(Obj, arg0->obj)->unk288);
        func_8012C928(SLOT_PTR(Obj, arg0->obj), 1.0f, 0, 0xFFFFE);
        if (--SLOT_PTR(Obj, arg0->obj)->timer < 0) {
            SLOT_PTR(Obj, arg0->obj)->state++;
        }
        break;
    case 2:
        func_8012F848(SLOT_PTR(Obj, arg0->obj), func_80130364(arg0, 6, 0), 1);
        func_8012C928(SLOT_PTR(Obj, arg0->obj), 2.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0);
        break;
    case 3:
        func_8012F848(SLOT_PTR(Obj, arg0->obj), 0x2F0A, 0);
        func_80131BD0(SLOT_PTR(Obj, arg0->obj), SLOT_PTR(Obj, arg0->obj)->unk288);
        if (--SLOT_PTR(Obj, arg0->obj)->timer < 0) {
            SLOT_PTR(Obj, arg0->obj)->state++;
        }
        break;
    case 4:
        func_8012F848(SLOT_PTR(Obj, arg0->obj), 0x2F10, 2);
        func_8012C928(SLOT_PTR(Obj, arg0->obj), 2.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0);
        break;
    case 5:
        func_8012F848(SLOT_PTR(Obj, arg0->obj), 0x2F0B, 0);
        func_80131BD0(SLOT_PTR(Obj, arg0->obj), SLOT_PTR(Obj, arg0->obj)->unk288);
        if (--SLOT_PTR(Obj, arg0->obj)->timer < 0) {
            SLOT_PTR(Obj, arg0->obj)->state++;
        }
        break;
    case 6:
        func_8012F848(SLOT_PTR(Obj, arg0->obj), 0x2F11, 2);
        func_8012C928(SLOT_PTR(Obj, arg0->obj), 2.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0x200);
        break;
    }
}
