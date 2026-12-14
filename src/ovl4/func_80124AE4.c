#include "common.h"

typedef struct R
{
  char pad0[0x20];
  u32 unk20;
} R;
typedef struct P
{
  char pad0[0x308];
  s16 unk308;
  char pad30A[6];
  SLOT_OF(R) unk310;
} P;
typedef struct O
{
  char pad0[0x18];
  s32 unk18;
  char pad1C[0x44];
  s32 unk60;
  char pad64[0xC];
  u32 unk70;
  u32 unk74;
  char pad78[0xA];
  u16 unk82;
  char pad84[6];
  u16 unk8A;
  u16 unk8C;
  char pad8E[0x10];
  s16 unk9E;
  char padA0[4];
  s16 unkA4;
  s16 unkA6;
  char padA8[0x44];
  u8 unkEC;
  char padED[0x1F];
  s32 unk10C;
  char pad110[0x1DC];
  u8 unk2EC;
  char pad2ED[0x44];
  s8 unk331;
  char pad332[5];
  s8 unk337;
  char pad338[0x10];
  SLOT_OF(void) unk348;
} O;
typedef struct A
{
  char pad0[0x2C];
  SLOT_OF(O) unk2C;
  char pad30[8];
  SLOT_OF(P) unk38;
} A;
extern s32 D_8014D1E8[];
extern f64 D_80150E50;
extern s32 D_80097EC0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
void func_80112074(P *);
#endif
s32 func_80130170(O *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 and func_801250C4 */
s32 func_801250C4(void);
s32 func_801128C8(O *, s32, s32);
#endif
s32 func_800EE4D4(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80017780 */
void func_80017780(s32, s32);
#endif
void func_800EBBF4(O *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012F848 */
void func_800EB6D4(O *, s32);
void func_8012F848(O *, s32, s32);
#endif
void func_8012F660(A *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
void func_8012C00C(O *, f32);
s32 func_8012C928(O *, f32, s32, s32);
#endif
s32 func_8012E040(s32);
s32 func_801202F4(O *);
void func_80124AE4(A *a)
{
  int new_var;
  u32 v1;
  O *top = SLOT_PTR(O, a->unk2C);
  switch (top->unk18)
  {
    case 0:
      if (!(top->unk74 & 0x80000))
    {
#ifdef TARGET_PC
      /* PC: the N64 call names one argument, but func_80112074 reads a second in a1, where top still is. The PC passes
       * it. */
      func_80112074(SLOT_PTR(void, a->unk38), SLOT_PTR(void, a->unk2C));
#else
      func_80112074(a->unk38);
#endif
    }
      if (SLOT_PTR(O, a->unk2C)->unk70 & 0x800)
    {
      switch (SLOT_PTR(P, a->unk38)->unk308)
      {
        case 0x107:
        case 0x10C:
        case 0x10F:
        case 0x110:
        case 0x111:
        case 0x113:
        case 0x116:
        case 0x117:
        case 0x118:
        case 0x119:
#ifndef TARGET_PC /* the statement does nothing; on the PC it would be a call */
          a->unk2C;
#endif
        case 0x3D:
        case 0x4B:
        case 0x100:
        case 0x101:
          SLOT_PTR(O, a->unk2C)->unk74 |= 0x20000;
          if (SLOT_PTR(R, SLOT_PTR(P, a->unk38)->unk310)->unk20 & 0x40)
        {
          new_var = 0x3152;
          SLOT_PTR(O, a->unk2C)->unk74 |= 0x400000;
        }
        else
        {
          new_var = 0x3115;
          SLOT_PTR(O, a->unk2C)->unk74 |= 0x100000;
        }
          break;
        case 0x109:
        case 0x10A:
          new_var = 0x3152;
          SLOT_PTR(O, a->unk2C)->unk74 |= 0x420000;
          break;
        case 0x105:
        case 0x106:
        case 0x108:
        case 0x10D:
        case 0x112:
          SLOT_PTR(O, a->unk2C)->unk74 |= 0x190000;
          func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x35);
          return;
      }
      if ((SLOT_PTR(O, a->unk2C)->unk82 & 1) && func_8012E040(100))
      {
        SLOT_PTR(O, a->unk2C)->unk74 |= 0x190000;
        func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x35);
        return;
      }
      func_8012F848(SLOT_PTR(void, a->unk2C), new_var + ((SLOT_PTR(O, a->unk2C)->unk74 >> 25) & 1), 3);
    }
    else
    {
      O *p;
      if (SLOT_PTR(O, a->unk2C)->unk74 & 0x40000)
      {
        switch (SLOT_PTR(O, a->unk2C)->unk331)
        {
          case 1:
            new_var = 0x30F5;
            break;
          case 2:
            new_var = 0x30F7;
            break;
          case 3:
            new_var = 0x30F9;
            break;
          case 4:
            new_var = 0x311F;
            break;
          case 5:
            new_var = 0x30FB;
            break;
          case 0: case 6: default:
            new_var = 0x30F3;
            break;
        }
      }
      p = SLOT_PTR(O, a->unk2C);
      if (p->unk74 & 0x20040)
      {
#ifdef TARGET_PC
        /* PC: the N64 call passes no argument: p is still in a0, where func_801250C4 reads it, and a1, its second
         * parameter, is not set. func_801250C4 sets that one itself when unk74 has one of the bits 0x1F00000, and the
         * functions that set the bits tested here set one of those too, so the PC can pass any value. */
        new_var = func_801250C4((struct Man *)p, 0);
#else
        new_var = func_801250C4();
#endif
        p = SLOT_PTR(O, a->unk2C);
      }
      v1 = p->unk74;
      if (v1 & 0x8000)
      {
        new_var = (p->unk337 * 2) + 0x3134;
      }
      if (v1 & 0x80)
      {
        new_var = p->unk337 + 0x3154;
      }
      if (v1 & 0x20)
      {
        new_var = 0x2F20;
      }
      if (v1 & 4)
      {
        new_var = 0x2F20;
        if (v1 & 8)
        {
          if (v1 & 0x2000000)
          {
            p->unk74 = v1 & 0xFDFFFFFF;
          }
          else
          {
            p->unk74 = v1 | 0x2000000;
          }
        }
      }
      if (SLOT_PTR(O, a->unk2C)->unk74 & 0x10)
      {
        new_var = (func_801128C8(SLOT_PTR(void, a->unk2C), 0, 0x10)) ? (0x2F20) : (0x2F1E);
      }
      if (SLOT_PTR(O, a->unk2C)->unk74 & 1)
      {
        new_var = (func_801128C8(SLOT_PTR(void, a->unk2C), 0, 0x11)) ? (0x2F30) : (0x2F2F);
      }
      v1 = SLOT_PTR(O, a->unk2C)->unk74;
      if (v1 & 2)
      {
        new_var = 0x2F30;
      }
      if (v1 & 0x100)
      {
        new_var = 0x3155;
      }
      if (v1 & 0x8000000)
      {
        new_var = 0x3244;
        func_80017780(SLOT_PTR(O, a->unk2C)->unk9E, (s16) func_800EE4D4(SLOT_PTR(void, SLOT_PTR(O, a->unk2C)->unk348)));
      }
      v1 = SLOT_PTR(O, a->unk2C)->unk74;
      if (v1 & 0x200)
      {
        SLOT_PTR(O, a->unk2C)->unk10C = D_8014D1E8[SLOT_PTR(O, a->unk2C)->unk60];
        func_800EBBF4(SLOT_PTR(O, a->unk2C), ((u8 *) SLOT_PTR(O, a->unk2C)) + 0xFC);
        func_8012F848(SLOT_PTR(void, a->unk2C), 0x326B, 2);
      }
      else
      {
        if (v1 & 0x1C00)
        {
          func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x70);
          return;
        }
        if (!(v1 & 0x201C3))
        {
          new_var += (v1 >> 25) & 1;
        }
        if (v1 & 0x13)
        {
          func_8012F848(SLOT_PTR(void, a->unk2C), new_var, 2);
        }
        else
        {
          func_8012F848(SLOT_PTR(void, a->unk2C), new_var, 3);
        }
      }
    }
      SLOT_PTR(O, a->unk2C)->unk18 = SLOT_PTR(O, a->unk2C)->unk18 + 1;
      break;
    case 1:
      if (func_80130170(top))
      {
        top = SLOT_PTR(O, a->unk2C);
        if (top->unkA4 >= (s32) (top->unk2EC * D_80150E50))
        {
          top->unk8A |= 0x2000;
        }
      }
      if (SLOT_PTR(O, a->unk2C)->unkA6 == 0x2F2F)
      {
        SLOT_PTR(O, a->unk2C)->unkEC |= 8;
      }
      if (((u16) (SLOT_PTR(O, a->unk2C)->unkA6 - 0x2F1E)) < 2)
      {
        SLOT_PTR(O, a->unk2C)->unkEC |= 1;
      }
      if ((((u16) (SLOT_PTR(O, a->unk2C)->unkA6 - 0x311F)) < 2) || (((u16) (SLOT_PTR(O, a->unk2C)->unkA6 - 0x3136)) < 2))
      {
        SLOT_PTR(O, a->unk2C)->unk8C |= 0x20;
      }
      if (!(SLOT_PTR(O, a->unk2C)->unk74 & 0x13))
      {
        func_8012C00C(SLOT_PTR(void, a->unk2C), 4.0f);
        if (!(SLOT_PTR(O, a->unk2C)->unk74 & 0x13))
        {
          if ((u16)func_8012C928(SLOT_PTR(void, a->unk2C), 2.0f, 0, 0xFFFFE) != 0)
          {
#ifdef TARGET_PC
            /* PC: the same text on more lines, because the handle macros make it longer. */
            if ((SLOT_PTR(O, a->unk2C)->unk82 & 1) && (SLOT_PTR(O, a->unk2C)->unk74 & 0x281C0) &&
                (SLOT_PTR(O, a->unk2C)->unkA4 < 5) && !(D_80097EC0 & 0x10000) &&
                func_801202F4(SLOT_PTR(O, a->unk2C)))
#else
            if ((a->unk2C->unk82 & 1) && (a->unk2C->unk74 & 0x281C0) && (a->unk2C->unkA4 < 5) && !(D_80097EC0 & 0x10000) && func_801202F4(a->unk2C))
#endif
            {
              func_800EB6D4(SLOT_PTR(void, a->unk2C), 0x70);
              return;
            }
          }
        }
      }
      func_8012F660(a, 0x200);
      break;
  }
}
