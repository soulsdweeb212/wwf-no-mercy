#include "common.h"

typedef struct 
{
  u32 w0;
  u32 w1;
} Gfx;
typedef struct 
{
  s8 p0;
  s8 p1;
  s8 a;
  s8 b;
  u8 pad[0x10];
  s32 f14;
  Gfx *dl;
  u32 f1C;
} Obj;
extern u16 D_80047EB2;
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
void func_8000F278(Obj *o)
{
  Gfx *g = o->dl;
  if ((o->f14 != 0) && (o->a < 9))
  {
    GFX(g++, ((o->b * 2) & 0xFFFF) | 0x03000000, ((o->b + o->a) * 2) & 0xFFFF);
  }
  GFX(g++, 0xE200001C, 0x0F0A4000);
  if (D_80047EB2 == 0)
  {
    GFX(g++, 0xFC45FE8B, -0x604);
    GFX(g++, 0xE3000A01, 0);
  }
  else
  {
    GFX(g++, 0xFC45FEA3, 0xF00FF83F);
    GFX(g++, 0xE3000A01, 0x100000);
  }
  if (o->f1C != 0)
  {
    GFX(g++, 0xDE010000, o->f1C - 0x80000000);
  }
  else
  {
    GFX(g++, 0xDF000000, 0);
  }
}
