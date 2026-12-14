#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007AC40 and D_8007B080, whose first unk18 field D_8007B098 is */
extern u8 D_8007B098[];
extern u8 D_8007AC40[];
#endif
extern s32 D_800500B8[];
extern u8 D_8007D78C;
extern f32 D_80050890[];
extern f64 D_80055D10;
extern f64 D_80055D18;
extern f32 D_8007D780;
extern f32 D_8007D784;
extern f32 D_8007D788;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038AC0 */
void func_80038AC0(void *, s32, s32, s32);
#endif
void func_8001B190(s32 n);
void func_8001B1D8(s32 n);
void func_8001B0B8(void);
static inline f32 inline_fn(f32 arg0)
{
  return arg0;
}

void func_8001B018(u16 a)
{
  f32 x = *(&D_80050890[a >> 1]);
  f32 *p = &D_80050890[a >> 1];
  double new_var;
  f32 *new_var2;
  f32 y;
  D_8007D780 = x;
  new_var2 = &(*p);
  y = (*new_var2) * D_80055D10;
  D_8007D784 = y;
  new_var = (x - inline_fn(y)) * D_80055D18;
  D_8007D788 = new_var;
}
