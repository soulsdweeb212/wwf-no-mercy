#include "common.h"

typedef struct T { char p0[0x24]; s16 u24; u16 u26; } T;
typedef struct S {
  char p0[0x14]; s32 u14; s32 u18; char p1C[0x20]; s32 u3C; char p40[0x42]; u16 u82; u16 u84; char p86[4];
  u16 u8A; char p8C[0xE]; u16 u9A; char p9C[8]; s16 uA4; s16 uA6; char pA8[0x28]; s16 uD0; char pD2[0x1D];
  u8 uEF; char pF0[0x10]; s32 u100; char p104[8]; s32 u10C; char p110[0x188]; s32 u298; char p29C[0xAC];
  SLOT_OF(T) u348; char p34C[4]; SLOT_OF(void) u350;
} S;
typedef struct A { char p0[0x2C]; SLOT_OF(S) u2C; } A;
extern char D_80146C28, D_80146C30, D_801470E8, D_801470F0, D_80147B7C, D_80147E28, D_80147E30;
extern char D_8014B784, D_8014B804, D_8014BD0C, D_8014C658, D_8014C6D8;
#ifdef TARGET_PC
/* PC: D_8016AE14 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE14 ((s32 *)(D_8016AE10 + 0x4))
#else
extern s32 D_8016AE14[];
#endif
void func_80141880();
void func_8012C070(void *, u16, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928, func_8012E13C, func_8012E294 and func_8012ED58 */
void func_8012C928(void *, f32, s32, s32);
s32 func_8012E13C();
s32 func_8012E294();
u16 func_8012ED58();
#endif
s32 func_8012F660();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
void func_8012F848();
void func_80134420();
#endif
s32 func_801356A4();
void func_8011FDE8(A *arg0)
{
  S *s0 = SLOT_PTR(S, arg0->u2C);
  s32 a1;
  u16 h;
  f32 f;
  switch (s0->u18)
  {
    case 0:
      if (s0->u84 & 1) {
        s0->u82 |= 2;
        func_80134420(s0, 0, 0);
        s0->u9A = func_8012ED58(((char *) SLOT_PTR(T, s0->u348)) + 0x18);
        if (s0->u9A & 0x300) s0->u350 = PTR_SLOT(&D_801470E8);
        if (s0->u9A & 0xC00) s0->u350 = PTR_SLOT(&D_801470F0);
        a1 = 0x2E4F;
        if (s0->u14 == 0x9B) a1 = 0x2E51;
        func_8012F848(s0, a1, 2);
      } else {
        s0->uD0 = 3;
        h = func_8012ED58(((char *) SLOT_PTR(T, s0->u348)) + 0x18);
        s0->u9A = h;
        if (SLOT_PTR(T, s0->u348)->u26 & 0x30E8) {
          if (s0->u14 == 0x9B) {
            if (SLOT_PTR(T, s0->u348)->u24 == 0xA6) {
              s0->u82 = 0x80;
              s0->u350 = PTR_SLOT(&D_8014BD0C);
            } else {
              s16 w = SLOT_PTR(T, s0->u348)->u24;
              if ((u16)(w - 0xC4) < 4) {
                s0->u82 = 0x200;
#ifdef TARGET_PC
                if (SLOT_PTR(T, s0->u348)->u24 == 0xC4 || SLOT_PTR(T, s0->u348)->u24 == 0xC6) s0->u350 = PTR_SLOT(&D_8014C6D8);
#else
                if ((s0->u348->u24 == 0xC4) | (s0->u348->u24 == 0xC6)) s0->u350 = &D_8014C6D8;
#endif
                else s0->u350 = PTR_SLOT(&D_8014C658);
              } else if ((u16)(w - 0x9C) < 4) {
                s0->u82 = 0x100;
                if (s0->u9A & 0x300) s0->u350 = PTR_SLOT(&D_8014B784);
                if (s0->u9A & 0xC00) s0->u350 = PTR_SLOT(&D_8014B804);
              } else {
                s0->u82 = 0x40;
                if (s0->u9A & 0x300) s0->u350 = PTR_SLOT(&D_80147E28);
                if (s0->u9A & 0xC00) s0->u350 = PTR_SLOT(&D_80147E30);
                if ((s0->uEF & 1) && (D_8016AE14[s0->u3C * 45] == 0x19)) func_80141880(s0, 0);
              }
            }
            a1 = 0x32DA;
          } else {
            s0->u84 |= 2;
            if (s0->u82 & 0x40) s0->u350 = PTR_SLOT(&D_80147B7C);
            s0->u82 = 4;
            a1 = 0x32DB;
          }
        } else {
          if (h & 0x300) s0->u350 = PTR_SLOT(&D_80146C28);
          if (s0->u9A & 0xC00) s0->u350 = PTR_SLOT(&D_80146C30);
          a1 = 0x2E4C;
          if (s0->u14 == 0x9B) {
            a1 = 0x2E4D;
            s0->u82 = (s0->u82 & 0xFFFB) | 3;
          } else {
            s0->u82 = (s0->u82 & 0xFFFE) | 6;
          }
        }
        func_8012F848(s0, a1, 3);
      }
      s0->u18 = s0->u18 + 1;
    case 1:
      if (s0->u84 & 1) {
        if (func_801356A4(s0, 0)) s0->u18 = s0->u18 + 1;
      } else {
        s0->u10C = func_8012E13C(s0->u10C, func_8012E294(s0->u298, s0->u10C) / s0->uD0);
        s0->uD0 = ((u16) s0->uD0) - 1;
        if (((s16) s0->uD0) <= 0) s0->u18 = s0->u18 + 1;
        if ((s0->u350 != 0) && (!(s0->u84 & 2))) func_8012C928(s0, 6.0f, 0, 0x2E);
      }
      break;
    case 2:
      if (s0->u350 == 0) {
        if ((!(s0->u84 & 2)) || (s0->uA4 >= 0xD)) {
          func_8012C070(s0, s0->u9A, 4.0f);
          func_8012C928(s0, 2.0f, 0, 0x2E);
        }
      } else {
        f = 6.0f;
        if (s0->u84 & 2) f = 2.0f;
        func_8012C928(s0, f, 0, 0x2E);
      }
      if ((s0->uA6 == 0x2E4D) && (s0->uA4 >= 0x11)) s0->u82 = 1;
      if ((s0->uA6 == 0x2E4C) && (s0->uA4 >= 0x15)) s0->u82 = 4;
      if (func_8012F660(arg0, 0)) {
        h = s0->u8A;
        if (h & 0x8000) {
          s0->u8A = h & 0x7FFF;
          s0->u82 = 4;
          s0->u100 = 0;
        }
      }
      break;
  }
}
