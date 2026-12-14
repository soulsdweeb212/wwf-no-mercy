/* func_80003094: hands the render thread func_80003138 an empty frame (NULL) and waits for its answer, which comes
 * when the thread has finished drawing the frame before. Nothing is drawn for NULL. Suggested name: waitForRender().
 * func_800030F4 is the same code; func_80003050 hands over a real frame. */
#include "common.h"

s32 func_80036CD0(s32 *, s32, s32);
s32 func_80036E00(s32 *, s32, s32);
extern s32 D_80060B00;
extern s32 D_80060B20;
extern s32 D_80060B3C;

void func_80003094(void) {
    D_80060B3C = 0;
    func_80036E00(&D_80060B00, 0, 1);
    func_80036CD0(&D_80060B20, 0, 1);
}
