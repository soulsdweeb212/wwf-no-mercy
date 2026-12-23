#include "common.h"

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
s32 func_801409D4_ovl5(s32, s32, s32, Arg *, s32, s32);
#endif

void func_8011D1A4_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Arg a;

    a.n = 10;
    a.x = arg0;
    a.y = arg1;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
     * port_decls.h), so the addresses pass whole. */
    func_801409D4_ovl5(0, 4, 0xB, (intptr_t)&a, 0, 0);
    func_801409D4_ovl5(0, 5, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 4, 0xB, &a, 0, 0);
    func_801409D4_ovl5(0, 5, 0xB, &a, 0, 0);
#endif
    a.y = arg1 + arg3;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 6, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 6, 0xB, &a, 0, 0);
#endif
    a.x = arg0 + arg2;
    a.y = arg1;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 7, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 7, 0xB, &a, 0, 0);
#endif
    a.x = arg2;
    a.y = arg3;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 4, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 4, 0xE, &a, 0, 0);
#endif
    a.x = arg2;
    a.y = 1.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 5, 0xE, (intptr_t)&a, 0, 0);
    func_801409D4_ovl5(0, 6, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 5, 0xE, &a, 0, 0);
    func_801409D4_ovl5(0, 6, 0xE, &a, 0, 0);
#endif
    a.x = 1.0f;
    a.y = arg3;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 7, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 7, 0xE, &a, 0, 0);
#endif
}
