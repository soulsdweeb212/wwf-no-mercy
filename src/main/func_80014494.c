#include "common.h"

typedef struct 
{
  u8 flags;
  u8 pad[0x26F];
} E;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80071DA0, an array of port.h's SceneNode */
extern char D_80071DA0[];
#endif
extern f32 D_80076CC0[];
extern f32 D_80076CD0[];
extern u16 D_80076CE0[];
extern u16 D_80076CE8[];
extern u8 D_80097FD8;
extern char D_800A4460[];
#ifdef TARGET_PC
/* PC: D_800A8BD4 is the byte at +0x254 of D_800A8980's records, which hold no address and have the N64's layout. */
#define D_800A8BD4 ((E *)((u8 *)D_800A8980 + 0x254))
#else
extern E D_800A8BD4[];
#endif
void func_80015540(void *, s16, f32, f32);
void func_80002268(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010C84 */
void func_80010C84(s16, void *, f32, u16);
#endif
void func_80014494(s16 arg0, f32 arg1, f32 arg2)
{
  s16 i = arg0;
#ifdef TARGET_PC
  void *p = D_80071DA0[i];
#else
  void *p = D_80071DA0 + (i * 0x1130);
#endif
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
#ifdef TARGET_PC
      /* PC: D_800A4460 is D_800A4050[0][20], whose records are larger than on the N64. func_80010C84 does not read
       * the fourth argument (its first use of a3 writes it), so the PC does not pass it. */
      func_80010C84(i, &D_800A4050[i][20], D_80076CC0[i]);
#else
      func_80010C84(i, D_800A4460 + (i * 0x5B0), D_80076CC0[i], t);
#endif
    }
    else
    {
      D_80076CE8[i]--;
    }
  }
}
