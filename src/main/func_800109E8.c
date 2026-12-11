#include "common.h"

typedef struct S88
{
  s32 a;
  u16 n;
  u16 i;
  s32 b;
  u16 m;
  u16 j;
} S88;
s32 func_800007D4(s32);
static inline u8 *inline_fn(s32 arg0)
{
  return (u8 *) func_800007D4((arg0 & 0xFFFF) * 8);
}

/* Hands out cnt display-list commands (8 bytes each) from the pool p (func_80010980.c), or from a new heap block when
 * p is NULL; NULL once the pool runs out. */
s32 func_800109E8(S88 *p, s32 cnt)
{
  u8 *r;
  s32 t = cnt;
  u16 idx;
  if (p != NULL)
  {
    idx = p->j;
    r = (u8 *) p->b;
    r = r + (idx * 8);
    idx += t;
    p->j = idx;
    r = (p->m >= idx) ? (r) : (0);
  }
  else
  {
    r = inline_fn(t);
  }
  return (s32) r;
}
