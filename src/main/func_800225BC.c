#include "common.h"

extern u8 D_80052884[];
extern u8 D_80084410[];
#ifdef TARGET_PC
/* PC: these names are inside the object at D_80084410. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_80084438 (D_80084410 + 0x28)
#define D_80084460 (D_80084410 + 0x50)
#else
extern u8 D_80084438[];
extern u8 D_80084460[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800220D0 */
void func_800220D0(void *, s32, s32, f32, f32, f32);
#endif
void func_800225BC(short arg0, s16 arg1, f32 arg2)
{
  s32 off;
  s32 idx;
  u32 i;
  u32 j;
  f32 f;
  idx = D_80052884[arg1];
  f = arg2;
  if (idx < 2)
  {
    f = -f;
  }
  if (180.0f < f)
  {
    f = 180.0f;
  }
  if (f < (-180.0f))
  {
    f = -180.0f;
  }
  switch ((s16) (arg0 - 1))
  {
    case 0:
      func_800220D0(D_80084460 + (idx * 0x78), (s16) arg0, 6, f, 0.0f, -10.0f);
      break;
    case 1:
      func_800220D0(D_80084460 + (idx * 0x78), (s16) arg0, 12, f, 0.0f, 10.0f);
      func_800220D0((D_80084460 - 0x28) + (idx * 0x78), (s16) arg0, 12, f, 0.0f, -10.0f);
      break;
    case 2:
      func_800220D0(D_80084410 + (idx * 0x78), (s16) arg0, 12, f, 0.0f, 10.0f);
      break;
    case 3:
      func_800220D0(D_80084460 + (idx * 0x78), (s16) arg0, 10, f, 0.0f, 15.0f);
      func_800220D0((D_80084460 - 0x28) + (idx * 0x78), (s16) arg0, 10, f, 0.0f, -15.0f);
      break;
    case 4:
      func_800220D0(D_80084438 + (idx * 0x78), (s16) arg0, 10, f, 0.0f, 15.0f);
      func_800220D0((D_80084438 - 0x28) + (idx * 0x78), (s16) arg0, 10, f, 0.0f, -15.0f);
      break;
    case 5:
      func_800220D0(D_80084460 + (idx * 0x78), (s16) arg0, 12, f, 60.0f, 0.0f);
      func_800220D0((D_80084460 - 0x28) + (idx * 0x78), (s16) arg0, 12, f, 40.0f, 0.0f);
      func_800220D0((D_80084460 - 0x50) + (idx * 0x78), (s16) arg0, 12, f, 20.0f, 0.0f);
      break;
    case 11:
      func_800220D0(D_80084460 + (idx * 0x78), (s16) arg0, 12, f, -60.0f, 0.0f);
      func_800220D0((D_80084460 - 0x28) + (idx * 0x78), (s16) arg0, 12, f, -40.0f, 0.0f);
      func_800220D0((D_80084460 - 0x50) + (idx * 0x78), (s16) arg0, 12, f, -20.0f, 0.0f);
      break;
    case 6:
      func_800220D0(D_80084460 + (idx * 0x78), (s16) arg0, 7, f, 65.0f, -3.0f);
      func_800220D0((D_80084460 - 0x28) + (idx * 0x78), (s16) arg0, 7, f, 40.0f, -3.0f);
      func_800220D0((D_80084460 - 0x50) + (idx * 0x78), (s16) arg0, 7, f, 20.0f, 0.0f);
      break;
    case 7:
      i = 0;
      off = idx * 0x78;
      for (; i < 3; i++)
        func_800220D0((D_80084410 + off) + (i * 0x28), (s16) arg0, 6, f, 0.0f, 10.0f);
      break;
    case 8:
      for (i = 0; i < 3; i++)
        func_800220D0((D_80084410 + idx * 0x78) + (i * 0x28), (s16) arg0, 4, -220.0f, 10.0f, -5.0f);
      i = 0;
      off = ((idx - 1) & 3) * 0x78;
      for (; i < 3; i++)
        func_800220D0((D_80084410 + off) + (i * 0x28), (s16) arg0, 4, 220.0f, 10.0f, -5.0f);
      break;
    case 9:
      for (j = 0; j < 4; j++)
        for (i = 0; i < 3; i++)
          func_800220D0((D_80084410 + (j * 0x78)) + (i * 0x28), (s16) arg0, 4, 0.0f, 0.0f, 6.0f);
      break;
    case 10:
      i = 0;
      idx = idx * 0x78;
      for (; i < 3; i++)
        func_800220D0((D_80084410 + idx) + (i * 0x28), 0, 0, 0.0f, 0.0f, 0.0f);
      break;
  }
}
