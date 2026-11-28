#include "common.h"

typedef struct 
{
  u8 pad[0x82];
  u16 f82;
  u8 pad1[16];
  u16 f94;
  u8 pad2[0x358 - 0x96];
} S358;
extern S358 *D_8016B8E8;
extern S358 *D_8016B8EC;
s32 func_800FCB5C(void)
{
  int new_var;
  s32 n = 0;
  s32 i = 0;
  s32 c;
  do
  {
    n = n + (D_8016B8EC[i].f94 & 1);
    i++;
  }
  while (i < 4);
  new_var = (D_8016B8E8->f94 ^ 1) & 1;
  c = n == 2;
  return (n = new_var) & c;
}

typedef struct 
{
  u8 pad[0x40];
  s16 f40;
  s16 f42;
  s32 pad44;
  s32 f48;
  s16 f4C;
} S4C;
extern S4C *D_8015A6F0;
extern s32 D_800A9950;
s32 func_800F609C(s32 a0, s32 a1, s32 a2);
typedef struct 
{
  u8 pad[0x14];
  s32 f14;
  s32 f18;
  u8 pad2[102];
  u16 f82;
  u8 pad3[26];
  s16 f9E;
  u8 pad4[0x308 - 0xA0];
  s16 f308;
} S9E;
typedef struct 
{
  u32 f0;
  u8 pad[32];
} E36;
typedef struct 
{
  u8 pad[0x60];
  E36 e[1];
} E19584;
extern S9E *D_8016B92C;
extern E19584 D_800AA050[];
s32 func_800F5D9C(void);
