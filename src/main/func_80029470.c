#include "common.h"

typedef struct 
{
  u8 b0;
  u8 p1[3];
  s32 f4;
  u8 p8[8];
  s32 f10;
  u8 p14[0x14];
  f32 f28;
  u8 p2c[0x2C];
  f32 f58;
  f32 f5C;
  f32 f60;
  u8 p64[8];
  f32 f6C;
  u8 p70[0xC];
  s32 f7C;
  u8 p80[0x18];
  s16 f98;
  s16 f9A;
  s16 f9C;
  s16 f9E;
  u16 fA0;
  s16 fA2;
  s16 fA4;
  u8 pA6[2];
  s16 fA8;
  u8 pAA[6];
  s16 fB0;
  u8 pB2[10];
  u8 bBC;
  u8 bBD;
  u8 bBE;
  u8 bBF;
  u8 pC0;
  u8 bC1;
  u8 bC2;
  u8 pC3[3];
  u8 bC6;
  u8 bC7;
  u8 bC8;
  u8 bC9;
  u8 pCA[2];
  u8 bCC;
  u8 pCD[6];
  u8 bD3;
  u8 pD4[0x68];
} Obj;
extern s32 D_8008D294;
extern s32 D_8008D2A8;
extern s32 D_8008D2AC;
void func_80029470(u8 *p)
{
  Obj *o = (Obj *) p;
  u8 keep = o->bC9;
  u32 i;
  s32 v;
  s16 t;
  o->f4 = 0;
  for (i = 0; i < 0x13C; i++)
  {
    *(p++) = 0;
  }

  o->bCC = 0xFF;
  o->bBE = 0xFF;
  t = 0x6000 / D_8008D294;
  o->fA8 = t;
  o->f9C = t;
  o->bD3 = 0x7F;
  o->bC1 = (o->bBC = 0x7F);
  o->bBD = 0x40;
  o->bBF = 1;
  o->bC6 = 1;
  o->bC8 = 0xF;
  o->bC7 = 0xFF;
  o->bC2 = 0x7F;
  v = D_8008D2A8;
  o->fA0 = 0xFFFF;
  o->f9A = 1;
  o->fA2 = 1;
  o->fA4 = 1;
  o->f10 = -1;
  o->f9E = 0x80;
  o->fB0 = 0x80;
  o->f98 = 0x80;
  o->f28 = 99.9f;
  o->f6C = 0.03125f;
  o->f58 = 1.0f;
  o->f5C = 0.003921569f;
  o->f60 = 0.06666667f;
  if (v == 0)
  {
    v = D_8008D2AC;
  }
  o->f7C = v;
  o->bC9 = keep;
}
