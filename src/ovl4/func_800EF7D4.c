#include "common.h"

typedef struct { char p0[0x18]; s32 f18; char p1c[0x64]; s16 f80; char p82[0x20]; s16 fA2; char pa4[0x5C]; f32 f100; char p104[0x20]; f32 f124; char p128[0x160]; s32 f288; f32 f28C; s32 f290; } E;
typedef struct { char p[0x2C]; SLOT_OF(E) f2C; } O;
extern void func_800EB948(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
extern void func_8012C928(void *, f32, s32, s32);
#endif
extern void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80131BD0 */
extern void func_8012F848(void *, s32, s32);
extern void func_80131BD0(void *, void *);
#endif
extern f64 D_8014EA00;
extern f64 D_8014EA08;

void func_800EF7D4(O *arg0) {
    switch (SLOT_PTR(E, arg0->f2C)->f18) {
    case 0:
        func_8012F848(SLOT_PTR(E, arg0->f2C), 0x3240, 9);
        SLOT_PTR(E, arg0->f2C)->f18++;
        break;
    case 1:
        if (SLOT_PTR(E, arg0->f2C)->fA2 == 1) {
            SLOT_PTR(E, arg0->f2C)->f288 = 0;
            SLOT_PTR(E, arg0->f2C)->f28C = -20.0f;
            SLOT_PTR(E, arg0->f2C)->f290 = 0;
            func_8012F848(SLOT_PTR(E, arg0->f2C), 0x3241, 9);
            SLOT_PTR(E, arg0->f2C)->f80 = 1;
            func_800EB948(SLOT_PTR(E, arg0->f2C), 2);
        }
        break;
    case 2:
        func_8012C928(SLOT_PTR(E, arg0->f2C), 4.0f, 0, 0xFFFFE);
        func_80131BD0(SLOT_PTR(E, arg0->f2C), &SLOT_PTR(E, arg0->f2C)->f288);
        SLOT_PTR(E, arg0->f2C)->f28C = SLOT_PTR(E, arg0->f2C)->f28C + D_8014EA00;
        if (SLOT_PTR(E, arg0->f2C)->f124 <= D_8014EA08) {
            SLOT_PTR(E, arg0->f2C)->f100 = 90.0f;
            func_8012F848(SLOT_PTR(E, arg0->f2C), 0x3242, 1);
            SLOT_PTR(E, arg0->f2C)->f18++;
        }
        break;
    case 3:
        func_8012C928(SLOT_PTR(E, arg0->f2C), 4.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0x265);
        break;
    }
}
