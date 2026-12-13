#include "common.h"

typedef struct {
  char p0[4]; int f4;
  char p8[4]; u16 hC; s16 hE; u16 h10; char p12[6]; int f18;
  char p1C[4]; int f20; char p24[0x24]; int f48;
  char p4c[0x14]; f32 f60;
} S;
typedef struct {
  char p0[0x14]; int f14;
  char p18[0x6A]; u16 h82;
  char p84[0x1A]; u16 h9E;
  char pA0[0x49]; u8 hE9;
} G;
extern G *D_8016B92C;
extern S *D_8015A6F0;
extern struct { char p[0x14]; int f14; } *D_8016B8E8;
extern u16 D_8014D258[];
extern f64 D_801501C0;
extern f64 D_801501C8;
extern char D_80159674[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
extern void func_800FCEB4();
#endif
extern int func_80105F14();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040, func_8012E1E4 and func_8012EA74 */
extern int func_8012E040();
extern int func_8012E1E4();
extern f32 func_8012EA74();
#endif
extern int func_80138B14();
void func_80105D14(void)
{
  int v;
  if ((D_8016B92C->hE9 & 0x10) || func_80138B14((s16)D_8016B92C->h9E)) {
    func_800FCEB4(0);
    return;
  }
  if (D_8016B92C->h9E & 2) {
    if (!(D_8016B92C->h82 & 2)) {
      func_800FCEB4(0);
      return;
    }
  } else {
    if (!(D_8016B92C->h82 & 2)) {
      func_800FCEB4(0);
      return;
    }
  }
  switch (D_8015A6F0->f4) {
  case 0:
    D_8015A6F0->f18 = 0x20;
    D_8015A6F0->h10 = D_8014D258[func_8012E1E4(D_80159674, (char *)D_8016B92C + 0x120)];
    D_8015A6F0->f4++;
    return;
  case 1:
    D_8015A6F0->hC = D_8015A6F0->h10;
    if ((f64)D_8015A6F0->f60 < D_801501C0 && func_8012E040(D_8015A6F0->f20)) {
      switch (D_8015A6F0->f48) {
      case 8:
      case 0xB:
        if (func_80105F14()) return;
      }
    }
    D_8015A6F0->f18--;
    if (D_8015A6F0->f18 > 0) {
      if ((f64)func_8012EA74(D_80159674, (char *)D_8016B92C + 0x120) < D_801501C8) {
        v = D_8016B92C->f14;
        if ((v == 1) | (v == 0x95)) {
          D_8015A6F0->hE = 8;
        } else {
          func_800FCEB4(0);
          return;
        }
      }
    } else {
      D_8015A6F0->f4 = 0;
    }
    if (D_8016B8E8->f14 == 1) return;
    break;
  default:
    return;
  }
  func_800FCEB4(0);
}
