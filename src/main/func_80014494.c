#include "common.h"

typedef struct 
{
  u8 flags;
  u8 pad[0x26F];
} E;
extern char D_80071DA0[];
extern f32 D_80076CC0[];
extern f32 D_80076CD0[];
extern u16 D_80076CE0[];
extern u16 D_80076CE8[];
extern u8 D_80097FD8;
extern char D_800A4460[];
extern E D_800A8BD4[];
void func_80015540(void *, s16, f32, f32);
void func_80002268(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010C84 */
void func_80010C84(s16, void *, f32, u16);
#endif
void func_80014494(s16 arg0, f32 arg1, f32 arg2)
{
  s16 i = arg0;
  void *p = D_80071DA0 + (i * 0x1130);
  func_80015540(p, i, arg1, arg2);
  func_80002268(p);
  if ((D_80097FD8 == 3) && (D_800A8BD4[i].flags & 4))
  {
    if (D_80076CE8[i] == 0)
    {
      int t;
      D_80076CC0[i] += D_80076CD0[i];
      if (D_80076CD0[i] > 0.0f)
      {
        if (D_80076CC0[i] >= 1.0f)
        {
          D_80076CC0[i] = 1.0f;
          D_800A8BD4[i].flags &= 0xFB;
        }
      }
      else
        if (D_80076CC0[i] <= 0.0f)
      {
        D_80076CC0[i] = 0.0f;
        D_800A8BD4[i].flags &= 0xFB;
      }
      i = arg0;
      t = D_80076CE0[i];
      D_80076CE8[i] = t;
      func_80010C84(i, D_800A4460 + (i * 0x5B0), D_80076CC0[i], t);
    }
    else
    {
      D_80076CE8[i]--;
    }
  }
}
