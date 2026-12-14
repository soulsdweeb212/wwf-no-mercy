#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0xA2 - 0x1C];
    s16 fA2;
    u8 padA4[0xB4 - 0xA4];
    s16 fB4;
} E;
typedef struct {
    u8 pad0[0x2C];
    SLOT_OF(E) e;
} S;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
s32 func_800EB6D4(E *, s32);
#endif
s16 func_8011241C(E *, s32, s32);
s32 func_8012F660(S *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
s32 func_8012F848(E *, s32, s32);
#endif
s32 func_80132C30(E *, s32, s32);

void func_800EFB70(S *s) {
    E *e = SLOT_PTR(E, s->e);
    switch (e->f18) {
    case 0:
        func_8012F848(e, 0x323B, 0xE);
        SLOT_PTR(E, s->e)->f18++;
        break;
    case 1:
        func_8012F660(s, 0);
        break;
    case 2:
        func_8012F848(e, 0x323C, 9);
        SLOT_PTR(E, s->e)->f18++;
        break;
    case 3:
        if (e->fA2 <= 0) {
            func_80132C30(e, 0, 0);
            SLOT_PTR(E, s->e)->fB4 = func_8011241C(SLOT_PTR(E, s->e), 0, 10);
            func_8012F848(SLOT_PTR(E, s->e), 0x323E, 9);
            func_800EB6D4(SLOT_PTR(E, s->e), 0xC6);
            SLOT_PTR(E, s->e)->f18 = 1;
        }
        break;
    }
}
