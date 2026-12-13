#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001A78, func_8000E1D8 and D_80047EB2 */
extern int func_80001A78(int, u8 *);
extern s16 D_80047EB2;
extern void func_8000E1D8(int, int, int, int, f32, f32, f32, f32, int);
#endif

void func_8000E6D0(u8 a, u8 b, u8 c, u8 d);

void func_8000E70C(void);

void func_8000E4F8(int a, int b, int c, int d, f32 w, f32 x, f32 y, f32 z, u16 e);

#ifdef TARGET_PC /* on PC, the parameters are the floats: docs/port.md, "port_decls.h" */
void func_8000E4BC(void *a, f32 b, f32 c, f32 d, f32 w, f32 x, f32 y, f32 z) {
#else
void func_8000E4BC(int a, int b, int c, int d, f32 w, f32 x, f32 y, f32 z) {
#endif
    func_8000E1D8(a, b, c, d, w, x, y, z, 0);
}
