#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 state;
    s32 f1C;
    u8 pad20[0x28];
    s32 f48;
    u8 pad4C[0x38];
    u16 flags;
} Obj;
typedef struct {
    u8 pad[0x2C];
    SLOT_OF(Obj) obj;
    SLOT_OF(void) other;
} Ctl;
s32 func_8012A400(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 and func_8012EAC4 */
void func_80112074(void *, void *);
void func_8012EAC4(s32, f32, void *);
#endif
void func_80141D70(s32, s32, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4, func_801128C8 and func_8012F848 */
s32 func_801128C8(void *, void *, s32);
void func_800EB6D4(void *, s32);
void func_8012F848(void *, s32, s32);
#endif
void func_8012F660(void *, s32);

void func_8012AE3C(Ctl *arg0) {
    s32 sp10[4];
    s32 s1;
    if (func_8012A400(SLOT_PTR(void, arg0->obj)) == 0) {
        switch (SLOT_PTR(Obj, arg0->obj)->state) {
        case 0:
            if (!(SLOT_PTR(Obj, arg0->obj)->flags & 4)) {
                func_80112074(SLOT_PTR(void, arg0->other), SLOT_PTR(void, arg0->obj));
            }
            s1 = 1;
            if (SLOT_PTR(Obj, arg0->obj)->flags & 2) {
                s1 = 2;
            }
#ifdef TARGET_PC
            /* PC: port_decls.h declares the last parameter f32 *. */
            func_8012EAC4(*(s32 *)((u8 *)SLOT_PTR(Obj, arg0->obj) + 0x10C), 1.0f, (f32 *)sp10);
#else
            func_8012EAC4(*(s32 *)((u8 *)arg0->obj + 0x10C), 1.0f, sp10);
#endif
            func_80141D70(*(s32 *)((u8 *)SLOT_PTR(Obj, arg0->obj) + 0x3C), s1, sp10);
#ifdef TARGET_PC
            /* PC: the same text on more lines, because the handle macros make it longer. */
            if ((SLOT_PTR(Obj, arg0->obj)->flags & 1) ||
                func_801128C8(SLOT_PTR(void, arg0->obj), SLOT_PTR(void, arg0->other), 0x13) ||
                SLOT_PTR(Obj, arg0->obj)->f1C == 0xBD) {
#else
            if ((arg0->obj->flags & 1) || func_801128C8(arg0->obj, arg0->other, 0x13) || arg0->obj->f1C == 0xBD) {
#endif
                func_800EB6D4(SLOT_PTR(void, arg0->obj), 0xB3);
            } else {
                func_8012F848(SLOT_PTR(void, arg0->obj), SLOT_PTR(Obj, arg0->obj)->f48 == 5 ? 0x32C3 : 0x32B2, 6);
                SLOT_PTR(Obj, arg0->obj)->state++;
            }
            break;
        case 1:
            func_8012F660(arg0, 0);
            break;
        }
    }
}
