#include "common.h"

typedef struct Brain {
    char pad0[0xC];
    s16 unkC;
} Brain;

extern f64 D_801503F8;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
extern Brain *D_8015A6F0;

void func_800FCEB4(s32);

void func_8010761C(void) {
    if (D_8015967C < D_801503F8) {
        func_800FCEB4(0);
    }
    D_8015A6F0->unkC = 0x400;
}
