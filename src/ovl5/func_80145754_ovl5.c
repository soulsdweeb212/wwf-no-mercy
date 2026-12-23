#include "common.h"

typedef struct {
    s32 n;
    f32 x, y, unkC, unk10;
} Arg;

#ifdef TARGET_PC
/* PC: D_8016D8A8 and D_8016D8AC are fields of the list D_8016D8A0 (port_decls.h's ScrollList). */
#define D_8016D8A8 (D_8016D8A0.x)
#define D_8016D8AC (D_8016D8A0.y)
#else
extern s32 D_8016D8A8;
extern s32 D_8016D8AC;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif

void func_80145754_ovl5(void) {
    Arg arg;
    s32 i;

    arg.n = 10;
    arg.x = D_8016D8A8;
    arg.y = D_8016D8AC;
    for (i = 0; i < 0x12; i++) {
        if (func_801409D4_ovl5(2, i, 0x16, 0, 0, 0) != 0) {
#ifdef TARGET_PC
            /* PC: the move's address passes whole (func_801409D4_ovl5 takes pointer-wide values). */
            func_801409D4_ovl5(2, i, 0xB, (intptr_t)&arg, 0, 1);
#else
            func_801409D4_ovl5(2, i, 0xB, &arg, 0, 1);
#endif
            func_801409D4_ovl5(2, i, 0xF, arg.n, 0, 1);
        }
        func_801409D4_ovl5(2, i, 0x26, 0, 0, 0);
    }
    for (i = 0x12; i < 0x16; i++) {
        if (func_801409D4_ovl5(2, i, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(2, i, 0xF, arg.n, 0, 1);
        }
    }
}
