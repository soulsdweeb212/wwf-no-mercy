#include "common.h"

typedef struct {
    u8 pad0[0x18]; s32 state;
    u8 pad1C[0x3C - 0x1C]; s32 f3C;
    u8 pad40[0xA4 - 0x40]; s16 fA4;
    u8 padA6[0x1EC - 0xA6];
    u8 f1EC[0x2F0 - 0x1EC];
    u8 lo; u8 hi;
} Inner;
typedef struct { u8 pad[0x2C]; SLOT_OF(Inner) p; } Outer;
void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
void func_8012F848(void *, s32, s32);
void func_80134420(void *, s32, s32);
#endif
s32 func_801356A4(void *, s32);
void func_80140694(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80144098 */
s32 func_80144098(void *, f32);
#endif

void func_80143A34(Outer *arg0) {
    Inner *a = SLOT_PTR(Inner, arg0->p);
    s32 t;
    switch (a->state) {
    case 0:
        func_8012F848(a, 0x2E7D, 2);
        SLOT_PTR(Inner, arg0->p)->lo--;
        SLOT_PTR(Inner, arg0->p)->hi++;
        func_80134420(SLOT_PTR(void, arg0->p), 0, 0);
        SLOT_PTR(Inner, arg0->p)->state++;
    case 1:
        if (func_801356A4(SLOT_PTR(void, arg0->p), 0) != 0) {
            SLOT_PTR(Inner, arg0->p)->state++;
        }
        return;
    case 2:
        if (a->fA4 >= a->lo && a->hi >= a->fA4) {
            t = func_80144098(a->f1EC, 100.0f);
            if (t != -1) {
                SLOT_PTR(Inner, arg0->p)->f3C = t;
                func_80140694(SLOT_PTR(void, arg0->p), 8);
                func_8012F848(SLOT_PTR(void, arg0->p), func_80142E24(SLOT_PTR(void, arg0->p)) + 0x30B2, 3);
                SLOT_PTR(Inner, arg0->p)->state++;
            }
        }
    case 3:
        func_8012F660(arg0, 0);
        break;
    }
}
