#include "common.h"

typedef struct B { u8 pad0[0x18]; s32 state; u16 f1C; u16 f1E; u16 f20; u8 pad22[0x7A]; u16 f9C; s16 f9E; u8 pad_a0[0x268]; s16 f308; } B;
typedef struct A { u8 pad0[0x20]; u16 f20; u8 pad22[0xA]; SLOT_OF(B) a; SLOT_OF(B) b; } A;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C, func_8012F848 and func_80134420 */
extern void func_8012CA7C(B *, B *, s32, s32);
extern void func_80134420(B *, B *, s32);
extern void func_8012F848(B *, s32, s32);
#endif
extern s32 func_801356A4(B *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
extern void func_800EC698(B *, s32, s32);
#endif
extern void func_800EB77C(B *, s32, B *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
extern s32 func_80130878(B *, s32);
#endif
extern void func_8012F660(A *, s32);

void func_800EA1E4(A *self) {
    u32 t;
    func_8012CA7C(SLOT_PTR(B, self->a), SLOT_PTR(B, self->b), 0, 0);
    switch (SLOT_PTR(B, self->a)->state) {
    case 0:
        func_80134420(SLOT_PTR(B, self->a), SLOT_PTR(B, self->b), 0);
        func_8012F848(SLOT_PTR(B, self->a), 0x2E71, 2);
        SLOT_PTR(B, self->a)->state++;
    case 1:
        if (func_801356A4(SLOT_PTR(B, self->a), 0) != 0) {
            SLOT_PTR(B, self->a)->state++;
        }
        break;
    case 2:
        if (SLOT_PTR(B, self->b)->f9C & 2) {
            if (!(SLOT_PTR(B, self->b)->f9C & 0x10)) {
                t = self->f20 & 0xC000;
                if (t != 0) {
                    if (t != 0xC000) {
                        if ((self->f20 & 0x8000) && SLOT_PTR(B, self->b)->f308 == 0xB7) {
                            SLOT_PTR(B, self->a)->f9C |= 8;
                        }
                        if ((self->f20 & 0x4000) && SLOT_PTR(B, self->b)->f308 == 0xB8) {
                            SLOT_PTR(B, self->a)->f9C |= 8;
                        }
                    }
                }
            }
            if (!(SLOT_PTR(B, self->a)->f9C & 8)) {
                SLOT_PTR(B, self->a)->state++;
                break;
            }
        }
        if ((SLOT_PTR(B, self->b)->f9C & 4) || (SLOT_PTR(B, self->a)->f9C & 8)) {
            func_800EC698(SLOT_PTR(B, self->a), SLOT_PTR(B, self->a)->f9E, 0xB6);
            func_800EB77C(SLOT_PTR(B, self->a), 0x69, SLOT_PTR(B, self->b), 0x6A);
            SLOT_PTR(B, self->a)->state = 3;
            SLOT_PTR(B, self->b)->state = 3;
        }
        break;
    case 3:
        func_8012F848(SLOT_PTR(B, self->a), func_80130878(SLOT_PTR(void, self->b), 1), 2);
        SLOT_PTR(B, self->a)->state++;
        break;
    case 4:
        func_8012F660(self, 0x1A00);
        break;
    }
}
