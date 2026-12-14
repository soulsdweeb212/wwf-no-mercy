#include "common.h"

typedef struct 
{
  char p0[0x68];
  f32 f68;
  char p6c[0x10];
  f32 f7C;
} P;
#ifdef TARGET_PC
/* PC: D_801594E2 is inside the object at D_801594E0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_801594E0[];
#define D_801594E2 ((s16 *)(D_801594E0 + 0x2))
#else
extern s16 D_801594E2[];
#endif
extern char D_8016B940[];
extern P *D_8015A6F0;
s32 func_800FAFDC(s32, s32 *, s32 *, void *);
void func_800FCEB4(s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
s32 func_800F96CC(s32 i)
{
  s32 b1[8];
  s32 b2[8];
  s32 m;
  s32 n;
  s32 r;
  s32 k;
  m = *((s16 *) (((char *) D_801594E2) + (i * 12)));
  n = func_800FAFDC(m, b1, b2, D_8016B940 + (i * 32));
  r = m - n;
  if (n != 0)
  {
    if (func_8012E040((r == 0) ? (0x3E8) : (0x190)))
    {
      k = func_8012DFF4() % n;
      switch (b1[k])
      {
        case 0xD1:
        case 0xD2:
        case 0xD5:
        case 0xD6:
          func_800FCEB4(k = (D_8015A6F0->f68 > D_8015A6F0->f7C) ? (0x30) : (0x16));
          return 1;

        case 0xD3:
        case 0xD4:
        case 0xD7:
        case 0xD8:
          func_800FCEB4(0x4D);
          return 1;

      }

    }
  }
  if (r > 0)
  {
    k = func_8012DFF4() % r;
    switch (b2[k])
    {
      case 0xD1:
      case 0xD2:
      case 0xD5:
      case 0xD6:
        func_800FCEB4((D_8015A6F0->f68 > D_8015A6F0->f7C) ? (0x30) : (0x16));
        return 1;

      case 0xD3:
      case 0xD4:
      case 0xD7:
      case 0xD8:
        func_800FCEB4(0x4D);
        return 1;

    }

    return 0;
  }
  return 0;
}
