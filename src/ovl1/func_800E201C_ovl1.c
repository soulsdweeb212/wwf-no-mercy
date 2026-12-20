#include "common.h"

#ifdef TARGET_PC
/* PC: the six floats are the six entries of D_80104540 (func_800E18E4_ovl1 fills them in a loop) (docs/port.md,
 * "Names inside other objects"). */
extern f32 D_80104540[6];
#define D_80104544 D_80104540[1]
#define D_80104548 D_80104540[2]
#define D_8010454C D_80104540[3]
#define D_80104550 D_80104540[4]
#define D_80104554 D_80104540[5]
#else
extern f32 D_80104540;
extern f32 D_80104544;
extern f32 D_80104548;
extern f32 D_8010454C;
extern f32 D_80104550;
extern f32 D_80104554;
#endif

void func_800E201C_ovl1(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5) {
#ifdef TARGET_PC
    /* PC: the first entry (see above). */
    *arg0 = D_80104540[0];
#else
    *arg0 = D_80104540;
#endif
    *arg1 = D_80104544;
    *arg2 = D_80104548;
    *arg3 = D_8010454C;
    *arg4 = D_80104550;
    *arg5 = D_80104554;
}
