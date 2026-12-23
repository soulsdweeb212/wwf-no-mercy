#include "common.h"

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5();
#endif
extern u32 D_8016D9D4;

void func_80121BD0_ovl5(u8 arg0) {
    Arg a;

    a.n = 5;
    if (D_8016D9D4 - 4 < 2) {
        if (arg0 == 0) {
            a.x = 260.0f;
            a.y = 70.0f;
        } else if (arg0 == 1) {
            a.x = 260.0f;
            a.y = 140.0f;
        } else {
            return;
        }
    } else {
        if (arg0 != 0) {
            return;
        }
        a.x = 260.0f;
        a.y = 120.0f;
    }
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
     * port_decls.h), so the addresses pass whole. */
    func_801409D4_ovl5(1, 0x37, 0xB, (intptr_t)&a, 0, 1);
#else
    func_801409D4_ovl5(1, 0x37, 0xB, &a, 0, 1);
#endif
    a.x = 2.0f;
    a.y = 2.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(1, 0x37, 0xE, (intptr_t)&a, 0, 1);
#else
    func_801409D4_ovl5(1, 0x37, 0xE, &a, 0, 1);
#endif
    func_801409D4_ovl5(1, 0x37, 0xF, a.n + 10, 0, 1);
}
