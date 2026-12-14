#include "common.h"

typedef struct Inner {
    char pad0[0x18];
    s32 state;
    char pad1c[0xA2 - 0x1C];
    s16 hA2;
    char pada4[0xB2 - 0xA4];
    s16 hB2;
} Inner;
typedef struct Outer {
    char pad0[0x2C];
    SLOT_OF(Inner) p2C;
    s32 u30;
} Outer;
s32 func_80130364(Outer *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012F848 */
void func_8012F848(Inner *, s32, s32);
void func_8012C928(Inner *, f32, s32, s32);
#endif
void func_800EC880(Inner *, s32);
void func_800EC8EC(Inner *, Inner *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(Inner *, s32, Inner *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Inner *, s32);
#endif
s32 func_8012A400(Inner *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
void func_80112074(Inner *, Inner *);
#endif

void func_800E8D28(Outer *arg0) {
    Inner *p = SLOT_PTR(Inner, arg0->p2C);

    switch (p->state) {
    case 0:
        func_8012F848(p, func_80130364(arg0, 3, 0), 1);
        p->state = p->state + 1;
        break;
    case 1:
        func_8012C928(p, 1.0f, 0, 2);
        if (p->hA2 <= 0) {
            func_800EC880(p, 3);
            func_800EC8EC(p, p);
#ifdef TARGET_PC
            /* PC: port_decls.h declares the function with a record type of its own, so the PC passes void pointers. */
            func_8011CF9C((void *)p, SLOT_PTR(void, arg0->u30), (void *)p);
#else
            func_8011CF9C(p, arg0->u30, p);
#endif
            func_8012F848(p, func_80130364(arg0, 2, 0), 3);
            func_800EB6D4(p, 0x4C);
            p->hB2 = 100;
            p->state = 1;
        }
        break;
    case 2:
        func_8012F848(p, func_80130364(arg0, 3, 0), 1);
        p->state = p->state + 1;
        break;
    case 3:
        func_8012C928(p, 1.0f, 0, 2);
        if (p->hA2 <= 0) {
            func_8012F848(p, func_80130364(arg0, 2, 0), 3);
            func_800EB6D4(p, 0x4C);
            p->hB2 = 100;
            p->state = 1;
        }
        break;
    case 4:
        if (func_8012A400(p) == 0) {
            func_8012F848(p, 0x32BF, 6);
            if (p->hA2 <= 0) {
                func_800EC880(p, 3);
                func_800EC8EC(p, p);
                func_80112074(p, p);
                func_8012F848(p, 0x32BE, 6);
                func_800EB6D4(p, 0x4C);
                p->hB2 = 100;
                p->state = 6;
            }
        }
        break;
    }
}
