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

/* func_800109E8: hands out cnt display-list commands (8 bytes each) from the pool p (func_80010980.c), or from a new
 * heap block when p is NULL; NULL once the pool runs out (its count j still grows). Suggested name:
 * poolTakeCommands(pool, cnt).
 *
 *     p ? (r = p->b + p->j * 8, p->j += cnt, p->j <= p->m ? r : NULL) : func_800007D4(cnt * 8)
 *
 * Callers: func_8000C398 (a part's triangle list and material list), func_8000D514, func_8000D688 and func_8000DDA4.
 * Only the low 16 bits of cnt count. */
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
