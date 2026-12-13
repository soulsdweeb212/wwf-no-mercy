#include "common.h"

s32 func_80004148(s16);
void bcopy(void *, s32, s16);
extern s32 D_80062DB0;
extern s32 D_80062C20;

s16 func_800028B4(s32 *, s16, s16);
s32 func_80002BB4(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80002DE4 */
void func_80002DE4(s32, s32, s32, s16);
#endif
extern s16 D_800619B4;
extern s32 *D_80061D40[];

s16 func_80004B7C(s16 a, s16 b, s16 c);

s16 func_80002FA4(s32 a, s16 b, s16 c) {
    s32 sp10;
    s32 t;
    s16 r;
    sp10 = func_80002BB4(a, c == 0);
    t = *D_80061D40[c];
    r = func_800028B4(&sp10, b, c);
    func_80002DE4(a, sp10, r >= D_800619B4, (s16)t);
    return r;
}
