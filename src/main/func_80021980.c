#include "common.h"

typedef struct 
{
  s16 ob[3];
  u16 flag;
  s16 tc[2];
  u8 cn[4];
} Vtx_t;
typedef union 
{
  Vtx_t v;
  long long force_align;
} Vtx;
#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode. */
typedef SceneNode S80021980;
#else
typedef struct 
{
  char pad[0xC];
  Vtx *v;
} S80021980;
#endif
s32 func_80036110();
extern s8 D_80052850[];
extern u8 D_80052854[];
extern u8 D_80052860[3][3][4];
void func_80021980(S80021980 *arg0, s16 arg1)
{
#ifdef TARGET_PC
  Vtx *v = arg0->vtx;
#else
  Vtx *v = arg0->v;
#endif
  s16 i;
  s32 j;
  s32 k;
  s32 idx = D_80052854[arg1];
  u8 *p0;
  u8 *p;
  u8 *q;
  u8 *r;
  s16 y;
  s32 t;
  s32 u;
  s32 c;
  for (i = 0; i < 7; i++)
  {
    y = (i * 74) - 224;
    p0 = D_80052860[0][idx];
    for (j = 0; j < 3; j++)
    {
      k = 0;
#ifdef TARGET_PC
      r = D_80052860[2][idx];
#else
      u = (s32)D_80052860[2];
      r = (u8 *)u + idx * 4;
#endif
      q = D_80052860[1][idx];
      p = p0;
      for (; k < 4; k++)
      {
        v->v.ob[0] = y;
        t = func_80036110();
        u = (t % 8) + 0xE0;
        v->v.tc[0] = (y + u) << 5;
        v->v.tc[1] = D_80052850[k] << 5;
        v->v.cn[0] = *p++;
        c = *q++;
        v->v.cn[1] = c;
        t = *r++;
        v->v.cn[2] = t;
        c = 0xFF;
        v->v.cn[3] = c;
        v++;
      }
    }
  }
}
