#include "common.h"

extern s32 D_800A10E4[];
extern s32 D_800A9950;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AAF4 */
s32 func_8000AAF4(s16, s16);
#endif
s16 func_80013F8C(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80013FA4 */
s16 func_80013FA4(s16);
#endif

s16 func_800DBA88(void)
{
  s16 a1;
  s16 s1;
  s16 idx;
  s16 r;
  u32 i;
  s32 mask;
  s32 found;
  if ((D_800A9950 & 0x100000) && !(D_800A10E4[2] & 1)) {
    r = 10;
  } else {
    found = -1;
    for (i = 0; i < 4; i++) {
      mask = 1 << i;
      if (D_800A10E4[2] & mask)
        found = i;
    }
    idx = found;
    s1 = 0;
    if (idx >= 0) {
      s1 = func_80013F8C(idx);
      a1 = func_80013FA4(idx);
    } else {
      a1 = 0;
    }
    if (s1 > 0) {
      r = func_8000AAF4(s1, a1);
      if (r < 0x17 || r > 0x4F)
        r = 0x16;
    } else {
      r = 0x16;
    }
  }
  return r;
}
