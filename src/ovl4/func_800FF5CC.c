#include "common.h"

#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle, and the type it stands for needs a name */
typedef struct { char p0[0x28]; f32 f28; char p2C[4]; f32 f30; } S8C;
#endif
typedef struct S2 {
  s32 u0; s32 u4; char p8[4]; u16 uC; char pE[2]; u16 u10; char p12[6]; s32 u18; char p1C[4];
  s32 u20; s32 u24; char p28[0x20]; s32 u48; char p4C[0x14]; f32 u60; char p64[4]; f32 u68; char p6C[0x20];
#ifdef TARGET_PC
  u32 u8C;
#else
  struct { char p0[0x28]; f32 f28; char p2C[4]; f32 f30; } *u8C;
#endif
  char p90[0xC]; s32 u9C; f32 uA0;
} S2;
typedef struct P { char p0[0x18]; s32 u18; char p1C[0x7C]; u16 u98; } P;
typedef struct Q { char p0[0x80]; u16 u80; } Q;
extern S2 *D_8015A6F0;
extern P *D_8016B8E8;
extern Q *D_80159618;
#ifdef TARGET_PC
/* PC: these names are inside the objects at D_8016B9C0 and D_80159674. Variables of their own would be other
 * memory, and the compiler takes two names for two objects, so the PC goes through those objects. */
extern f32 D_8016B9C0[3];
extern f32 D_80159674[3];
#define D_8016B9C0 D_8016B9C0[0]
#define D_80159674 D_80159674[0]
#define D_8016B9C8 (&D_8016B9C0)[2]
#define D_8015967C (&D_80159674)[2]
#else
extern f32 D_8016B9C0, D_80159674, D_8016B9C8, D_8015967C;
#endif
extern s32 D_80145D24[];
extern u16 D_80145D14[], D_80145D1C[], D_8014D218[];
extern f64 D_8014FD40, D_8014FD48, D_8014FD50, D_8014FD58;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C();
#endif
s32 func_8012E1B4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC and func_8012E040 */
f32 func_800FD5FC();
s32 func_8012E040();
#endif
s32 func_8012DFF4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
void func_800FCEB4();
#endif
void func_800FF5CC(void)
{
  f64 lim;
  s32 t;
  s32 r;
  f32 d;
  f32 z;
  f32 *pf;
  u16 h;
  P *p;
  S2 *s;
  switch (D_8015A6F0->u4)
  {
    case 0:
      D_8015A6F0->uA0 = 0;
      t = (D_8015A6F0->u9C = func_8012E1B4(func_8012EA9C(&D_8016B9C0, &D_80159674)));
      lim = D_8014FD40;
      if (lim < func_800FD5FC(t, &D_8016B9C0)) {
        D_8015A6F0->u18 = 0;
        D_8015A6F0->u4 = 2;
        break;
      }
      D_8015A6F0->u18 = 0xF;
      if (lim < func_800FD5FC(D_80145D24[D_8015A6F0->u9C], &D_8016B9C0)) {
        p = D_8016B8E8;
        h = (D_8015A6F0->u10 = D_80145D14[D_8015A6F0->u9C]);
        if (h & p->u98) {
          D_8015A6F0->u18 = 0x2D;
          D_8015A6F0->u10 = D_80145D14[D_8015A6F0->u9C ^ 2];
        }
      } else {
        p = D_8016B8E8;
        h = (D_8015A6F0->u10 = D_80145D1C[D_8015A6F0->u9C]);
        if (h & p->u98) {
          D_8015A6F0->u18 = 0x2D;
          D_8015A6F0->u10 = D_80145D14[D_8015A6F0->u9C ^ 2];
        }
      }
      D_8015A6F0->u4 = 1;
      break;
    case 1:
      if (D_8015A6F0->u24 != 1) { func_800FCEB4(0); break; }
      if ((--D_8015A6F0->u18) > 0) {
        D_8015A6F0->uC = D_8015A6F0->u10;
      } else {
        D_8015A6F0->u4 = 0;
      }
      break;
    case 2:
      if (D_8015A6F0->u24 != 1) { func_800FCEB4(0); break; }
      switch (D_8015A6F0->u9C) {
        case 0:
        case 2:
          if (D_80159674 > D_8016B9C0) D_8015A6F0->u10 = 0x200;
          else D_8015A6F0->u10 = 0x100;
          break;
        case 1:
        case 3:
          if (D_8015967C > D_8016B9C8) D_8015A6F0->u10 = 0x400;
          else D_8015A6F0->u10 = 0x800;
          break;
      }
      D_8015A6F0->u4 += 1;
      break;
    case 3:
      if (D_8015A6F0->u24 != 1) { func_800FCEB4(0); break; }
      switch (D_8015A6F0->u9C) {
        case 0:
        case 2:
          d = func_8012E0F0(D_80159674 - D_8016B9C0);
          break;
        case 1:
        default:
          d = func_8012E0F0(D_8015967C - D_8016B9C8);
          break;
      }
      if (((f64) d) < D_8014FD48) {
        s = D_8015A6F0;
        s->uC = D_8014D218[s->u9C] | 4;
        if (s->u0 == 0xD) {
          z = SLOT_PTR(S8C, s->u8C)->f28;
          s->u10 = 0x4000;
        } else {
          z = SLOT_PTR(S8C, s->u8C)->f30;
          s->u10 = 0xC000;
        }
        pf = &s->uA0;
        *pf = z;
        D_8015A6F0->u4 += 1;
      } else {
        D_8015A6F0->uC = D_8015A6F0->u10;
      }
      break;
    case 4:
      if (D_8015A6F0->u24 == 2) break;
      if (D_8015A6F0->u24 == 4) { D_8015A6F0->u4 += 1; break; }
      func_800FCEB4(0);
      break;
    case 5:
      if (D_8015A6F0->u24 == 2) { D_8015A6F0->u4 += 1; break; }
      if (D_8015A6F0->u24 == 4) break;
      func_800FCEB4(0);
      break;
    case 6:
      switch (D_8015A6F0->u24) {
      case 2:
        if (D_8016B8E8->u18 != 2) break;
        if ((D_8015A6F0->u60 < D_8014FD50) && func_8012E040(D_8015A6F0->u20)) {
          switch (D_8015A6F0->u48) {
          case 8:
          case 0xB:
            D_8015A6F0->uC = 0x20;
            return;
          }
        }
        if (D_8015A6F0->u68 < (D_8015A6F0->uA0 + D_8014FD58)) {
          if (D_80159618->u80 & 5) {
            if (!func_8012E040(D_8015A6F0->u20)) { func_800FCEB4(0x77); break; }
            r = func_8012DFF4();
            if (r < 0xC8) D_8015A6F0->uC = 0x10;
            else if (r < 0x258) D_8015A6F0->uC = 0x20;
            else func_800FCEB4(0x77);
          } else {
            D_8015A6F0->uC = D_8015A6F0->u10;
          }
        }
        break;
      case 4:
        func_800FCEB4(0x77);
        break;
      case 5:
      case 8:
        break;
      default:
        func_800FCEB4(0);
        break;
      }
      break;
  }
}
