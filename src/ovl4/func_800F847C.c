#include "common.h"

typedef struct { s32 a; s32 b; } S847C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC and func_8012E1E4 */
f32 func_800FD5FC(s32, void *);
u32 func_8012E1E4(void *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(s32, s32);
#endif
extern f64 D_8014F208;
extern f64 D_8014F210;
extern char D_80159674[];
#ifdef TARGET_PC
extern struct Obj_80131C40 *D_8016B8E8; /* PC: an address, 8 bytes wide */
#else
extern s32 D_8016B8E8;
#endif
extern char D_8016B9C0[];

s32 func_800F847C(S847C *arg0) {
    f32 fs2;
    f32 fs0;
    f32 fv0;
    f64 fs1;
    f64 fv1;
    s32 s2;
    u32 v0;

    fs2 = func_80131C40(D_8016B8E8, 8);
    fs1 = D_8014F208;
    fs0 = fs2 * 7.0f + fs1;
    v0 = func_8012E1E4(D_80159674, D_8016B9C0);
    s2 = ((s32)((v0 >> 31) + v0) >> 1) ^ 2;
    fv0 = func_800FD5FC(s2, D_80159674);
    if (fs0 < fv0) {
        fv1 = fv0;
        if (fv1 < D_8014F210) {
            if (arg0 != NULL) {
                arg0->a = s2;
                arg0->b = (s8)((fv1 - fs1) / fs2);
            }
            return 1;
        }
    }
    return 0;
}
