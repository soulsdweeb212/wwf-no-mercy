#include "common.h"

typedef struct 
{
  s16 ob[3];
  u16 flag;
  s16 tc[2];
  u8 cn[4];
} Vtx;
#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef ModelPart Sprite;
typedef SceneNode SprOut;
#else
typedef struct 
{
  u8 pad0[8];
  s16 w;
  s16 h;
  u8 padC[0x14 - 0xC];
  Vtx *vtx;
  s32 tex;
} Sprite;
#endif
typedef struct 
{
  s16 x;
  s16 y;
  f32 ax;
  f32 ay;
  f32 sx;
  f32 sy;
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} SprParam;
#ifndef TARGET_PC /* on PC, defined above */
typedef struct 
{
  u8 pad0[0x10];
  s32 tex;
} SprOut;
#endif
extern f64 D_8014E178;
inline static void setv(Vtx *v, s16 x, s16 y, s16 s, s16 t, u8 r, u8 g, u8 b, u8 a)
{
  v->ob[0] = x;
  v->ob[1] = y;
  v->ob[2] = 0;
  v->flag = 0;
  v->tc[0] = s;
  v->tc[1] = t;
  v->cn[0] = r;
  v->cn[1] = g;
  v->cn[2] = b;
  v->cn[3] = a;
}
inline static void setv2(Vtx *v, s16 x, s16 y, s16 s, s16 t, u8 r, u8 g, u8 b, u8 a)
{
  v->ob[0] = x;
  v->ob[2] = 0;
  v->flag = 0;
  v->tc[0] = s;
  v->tc[1] = t;
  v->ob[1] = y;
  v->cn[0] = r;
  v->cn[1] = g;
  v->cn[2] = b;
  v->cn[3] = a;
}

void func_800DC85C(SprOut *out, Sprite *spr, SprParam *p)
{
  Vtx *v = spr->vtx;
#ifdef TARGET_PC
  s16 sw = spr->texWidth;
  s16 sh = spr->texHeight;
#else
  s16 sw = spr->w;
  s16 sh = spr->h;
#endif
  f32 w = sw * p->sx;
  f32 h = sh * p->sy;
  s32 x = p->x;
  f32 ax = p->ax;
  s32 y = p->y;
  f32 ay = p->ay;
  s16 x0;
  s16 y0;
  s16 x1;
  s16 y1;
  s16 s;
  s16 t;
  x0 = x - (w * ax);
  y0 = y - (h * ay);
  setv(v++, x0, y0, 0x30, 0x30, p->r, p->g, p->b, p->a);
  y1 = y + (h * (D_8014E178 - ay));
  x1 = x + (w * (D_8014E178 - ax));
  t = (sh << 5) - 16;
  setv2(v++, x0, y1, 0x30, t, p->r, p->g, p->b, p->a);
  s = (sw << 5) - 16;
  setv(v++, x1, y0, s, 0x30, p->r, p->g, p->b, p->a);
  setv(v++, x1, y1, s, t, p->r, p->g, p->b, p->a);
  if (out != NULL)
  {
#ifdef TARGET_PC
    out->dl = spr->dl;
#else
    out->tex = spr->tex;
#endif
  }
}
