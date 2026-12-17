#include "common.h"

s32 func_8000423C();
s32 func_800043D0();
s32 func_80004CE4();
void func_8002FED0();
void func_80036B60(void *, void *, s32);
extern u8 D_80043640;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80062C20, the image's address */
extern s32 D_80062C20;
#endif
extern s32 D_80062C24;
extern s32 D_80062FC0;
extern s32 D_80062FC8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80004148; this file calls neither */
s16 func_80004148(s16);
void bcopy(void *, s32, s16);
#endif
extern s32 D_80062DB0;

s16 func_800028B4(s32 *, s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80002BB4 and func_80002DE4 */
s32 func_80002BB4(s32);
void func_80002DE4(s32, s32, s32, s16);
#endif
extern s16 D_800619B4;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80061D40 */
extern s32 *D_80061D40[];
#endif

#ifdef TARGET_PC
/* PC: the image is an address, an s32 on the N64 (port_decls.h). */
s32 func_80004C28(u8 *image, s32 size) {
    s32 r;

    if (D_80043640 != 0) {
        func_8002FED0();
        func_80036B60(&D_80062FC8, &D_80062FC0, 1);
        D_80043640 = 0;
    }
    D_80062C20 = image;
    D_80062C24 = size;
    r = func_800043D0();
    if (r == -1) {
        r = func_80004CE4();
    }
    if (r != -1) {
        func_8000423C();
    }
    return r;
}
#else
s32 func_80004C28(s32 a, s32 b) {
    s32 r;
    if (D_80043640 != 0) {
        func_8002FED0();
        func_80036B60(&D_80062FC8, &D_80062FC0, 1);
        D_80043640 = 0;
    }
    D_80062C20 = a;
    D_80062C24 = b;
    r = func_800043D0();
    if (r != -1 || (r = func_80004CE4()) != -1) {
        func_8000423C();
    }
    return r;
}


#endif
