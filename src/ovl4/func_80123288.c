#include "common.h"

typedef struct Obj
{
  s32 unk0;
  char pad4[0x14];
  s32 unk18;
  char pad1C[8];
  s32 unk24;
  char pad28[0x38];
  s32 unk60;
  char pad64[0x1C];
  u16 unk80;
  u16 unk82;
  char pad84[6];
  u16 unk8A;
  char pad8C[0x16];
  s16 unkA2;
  s16 unkA4;
  char padA6[0x46];
  u32 unkEC;
  char padF0[0x1C];
  s32 unk10C;
  char pad110[0x1A8];
  f32 unk2B8;
  char pad2BC[0x34];
  u8 unk2F0;
} Obj;
typedef struct Arg
{
  s32 unk0;
  char pad4[0x1C];
  u16 unk20;
  char pad22[0xA];
  SLOT_OF(Obj) unk2C;
  SLOT_OF(Obj) unk30;
} Arg;
extern s32 D_8014D1D8[];
extern s32 D_8014DB60[];
extern f64 D_80150DF0;
extern f64 D_80150DF8;
extern f64 D_80150E00;
extern f64 D_80150E08;
extern f64 D_80150E10;
extern s32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
s32 func_80130878(void *, s32);
#endif
void func_80132AC0(s32);
void func_80132AE8(s32, void *);
void func_80131E08(void *, u16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
void func_800EBA84(void *, s32, s32, s32);
void func_800EB6D4(void *, s32);
#endif
void func_8013E6C0(void *);
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 and func_8012F848 */
void func_800EC698(void *, s32, s32);
void func_8012F848(void *, s32, s32);
#endif
s32 func_8012069C(void *, s32, s32);
void func_80121330(void *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
void func_8012C00C(void *, f32);
#endif
void func_80122B18(void *);
void func_8012F660(void *, s32);
void func_80123288(Arg *a)
{
  s32 v;
  s32 w;
  u32 fl;
  switch (SLOT_PTR(Obj, a->unk2C)->unk18)
  {
    case 0:
      func_80132AC0(a->unk0);
      SLOT_PTR(Obj, a->unk2C)->unk18 = SLOT_PTR(Obj, a->unk2C)->unk18 + 1;

    case 1:
      if (SLOT_PTR(Obj, a->unk2C)->unk8A & 0x80)
    {
      if (SLOT_PTR(Obj, a->unk2C)->unkA2 <= 0)
      {
        SLOT_PTR(Obj, a->unk2C)->unk8A &= 0xFF7F;
      }
    }
      if ((!(SLOT_PTR(Obj, a->unk2C)->unk8A & 0x80)) && (!(SLOT_PTR(Obj, a->unk2C)->unk82 & 2)))
    {
      func_80131E08(a, a->unk20, 2);
      func_800EBA84(SLOT_PTR(void, a->unk2C), SLOT_PTR(Obj, a->unk2C)->unk24, 0x155, 0x200);
    }
      func_80132AE8(a->unk0, ((u8 *) SLOT_PTR(Obj, a->unk2C)) + 0xED);
      if (!(((u8 *) SLOT_PTR(Obj, a->unk2C))[0xED] & 3))
    {
      return;
    }
#ifdef TARGET_PC
      /* PC: the N64 reads the four bytes at +0xEC as one number. 0xC0000 and 0x40000 lie in its second highest byte,
       * the one at +0xED: 0xC and 4 there. */
      if ((((u8 *) SLOT_PTR(Obj, a->unk2C))[0xED] & 0xC) == 4)
#else
      if ((SLOT_PTR(Obj, a->unk2C)->unkEC & 0xC0000) == 0x40000)
#endif
    {
      func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x50);
      SLOT_PTR(Obj, a->unk2C)->unk18 = 1;
      return;
    }
      if (((u8 *) SLOT_PTR(Obj, a->unk2C))[0xED] & 1)
    {
      if (!(SLOT_PTR(Obj, a->unk2C)->unk82 & 2))
      {
        if (((u8 *) SLOT_PTR(Obj, a->unk2C))[0xEF] & 1)
        {
          func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x27);
        }
        else
        {
          func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x23);
        }
        return;
      }
      func_8013E6C0(a);
      return;
    }
      if (SLOT_PTR(Obj, a->unk2C)->unk82 & 2)
    {
      func_8013E6C0(a);
      return;
    }
      if (SLOT_PTR(Obj, a->unk2C)->unk82 & 1)
    {
#ifdef TARGET_PC
      /* PC: the same text on more lines, because the handle macros make it longer. */
      if (((SLOT_PTR(Obj, a->unk30)->unk82 & 0x400) && (((f64) SLOT_PTR(Obj, a->unk2C)->unk2B8) < D_80150DF0)) &&
          ((v = func_8012E0DC(func_8012E294(D_8014D1D8[SLOT_PTR(Obj, a->unk30)->unk60],
                                            SLOT_PTR(Obj, a->unk2C)->unk24))) < 0x400))
#else
      if (((a->unk30->unk82 & 0x400) && (((f64) a->unk2C->unk2B8) < D_80150DF0)) && ((v = func_8012E0DC(func_8012E294(D_8014D1D8[a->unk30->unk60], a->unk2C->unk24))) < 0x400))
#endif
      {
        func_800EB6D4(SLOT_PTR(void, a->unk2C), 0xC9);
        return;
      }
    }
      if (((u8 *) SLOT_PTR(Obj, a->unk2C))[0xEF] & 1)
    {
      func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x26);
      return;
    }
#ifdef TARGET_PC
      /* PC: the same text on more lines, because the handle macros make it longer. */
      if ((((SLOT_PTR(Obj, a->unk2C)->unk82 & 0x3C0) && (SLOT_PTR(Obj, a->unk30)->unk82 & 4)) &&
           (((f64) SLOT_PTR(Obj, a->unk2C)->unk2B8) < D_80150DF8)) &&
          (func_8012E0DC(func_8012E294(SLOT_PTR(Obj, a->unk2C)->unk24, SLOT_PTR(Obj, a->unk2C)->unk10C)) < 0x400))
#else
      if ((((a->unk2C->unk82 & 0x3C0) && (a->unk30->unk82 & 4)) && (((f64) a->unk2C->unk2B8) < D_80150DF8)) && (func_8012E0DC(func_8012E294(a->unk2C->unk24, a->unk2C->unk10C)) < 0x400))
#endif
    {
      func_800EB6D4(SLOT_PTR(void, a->unk2C), 0xBF);
      return;
    }
#ifdef TARGET_PC
      /* PC: the same text on more lines, because the handle macros make it longer. */
      if (((SLOT_PTR(Obj, a->unk30)->unk80 & 0x20) &&
           ((SLOT_PTR(Obj, a->unk2C)->unk82 & SLOT_PTR(Obj, a->unk30)->unk82) & 0x3C5)) &&
          (func_8012E0DC(func_8012E294(SLOT_PTR(Obj, a->unk2C)->unk10C, SLOT_PTR(Obj, a->unk30)->unk10C)) > 0x600))
#else
      if (((a->unk30->unk80 & 0x20) && ((a->unk2C->unk82 & a->unk30->unk82) & 0x3C5)) && (func_8012E0DC(func_8012E294(a->unk2C->unk10C, a->unk30->unk10C)) > 0x600))
#endif
    {
      func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x24);
      return;
    }
#ifdef TARGET_PC
      /* PC: the same text on more lines, because the handle macros make it longer. */
      if (((((u8 *) SLOT_PTR(Obj, a->unk30))[0xEC] & 1) &&
           ((SLOT_PTR(Obj, a->unk2C)->unk82 & SLOT_PTR(Obj, a->unk30)->unk82) & 1)) &&
          (((f64) SLOT_PTR(Obj, a->unk2C)->unk2B8) < D_80150E00))
#else
      if (((((u8 *) a->unk30)[0xEC] & 1) && ((a->unk2C->unk82 & a->unk30->unk82) & 1)) && (((f64) a->unk2C->unk2B8) < D_80150E00))
#endif
    {
      func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x2B);
      return;
    }
#ifdef TARGET_PC
      /* PC: the same text on more lines, because the handle macros make it longer. */
      if (((((u8 *) SLOT_PTR(Obj, a->unk30))[0xEC] & 8) &&
           ((SLOT_PTR(Obj, a->unk2C)->unk82 & SLOT_PTR(Obj, a->unk30)->unk82) & 1)) &&
          (((f64) SLOT_PTR(Obj, a->unk2C)->unk2B8) < D_80150E08))
#else
      if (((((u8 *) a->unk30)[0xEC] & 8) && ((a->unk2C->unk82 & a->unk30->unk82) & 1)) && (((f64) a->unk2C->unk2B8) < D_80150E08))
#endif
    {
      func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x2C);
      return;
    }
      v = 0xAE;
      if (((f64) SLOT_PTR(Obj, a->unk2C)->unk2B8) < D_80150E10)
    {
      v = 0xAC;
    }
      fl = ((u8 *) SLOT_PTR(Obj, a->unk2C))[0xED] & 0x20;
      func_800EC698(SLOT_PTR(void, a->unk2C), a->unk0, v + (fl > 0));
      func_8012F848(SLOT_PTR(void, a->unk2C), func_80130878(SLOT_PTR(void, a->unk2C), 0), 3);
      SLOT_PTR(Obj, a->unk2C)->unk18 = SLOT_PTR(Obj, a->unk2C)->unk18 + 1;
      return;

    case 2:
      D_80162A7C &= ~D_8014DB60[a->unk0];
    {
      u8 t = SLOT_PTR(Obj, a->unk2C)->unk2F0;
      s16 h = SLOT_PTR(Obj, a->unk2C)->unkA4;
      if (h < (t >> 1))
      {
        func_800EBA84(SLOT_PTR(void, a->unk2C), SLOT_PTR(Obj, a->unk2C)->unk24, 0x16, 0);
      }
      else
        if (h < t)
      {
        func_800EBA84(SLOT_PTR(void, a->unk2C), SLOT_PTR(Obj, a->unk2C)->unk24, 0xB, 0);
      }
    }
      w = func_8012069C(SLOT_PTR(void, a->unk2C), 0, 1);
      if (w != (-1))
    {
      SLOT_PTR(Obj, a->unk2C)->unk18 = SLOT_PTR(Obj, a->unk2C)->unk18 + 1;
      func_80121330(SLOT_PTR(void, a->unk2C), w, 1);
    }

    case 3:
      func_8012C00C(SLOT_PTR(void, a->unk2C), 2.0f);
      func_80122B18(SLOT_PTR(void, a->unk2C));
      func_8012F660(a, 0);
  }

}
