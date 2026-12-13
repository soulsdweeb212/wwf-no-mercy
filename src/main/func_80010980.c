#include "common.h"

#ifdef TARGET_PC
/* PC: pool is a model pool (port.h's ModelPool), whose memory is a pointer, and the result is an address: the first
 * of cnt vertices, 16 bytes each as on N64, from the pool's next unused one, or NULL once the pool runs out (its count of used ones still
 * grows, as on N64). Without a pool they come from the heap. */
void *func_80010980(void *pool, s32 cnt)
{
  ModelPool *p = pool;
  u16 idx;
  u8 *r;
  if (p != NULL)
  {
    idx = p->vtxUsed;
    r = p->vtx + idx * 16;
    idx += cnt;
    p->vtxUsed = idx;
    return (p->vtxCap >= idx) ? (r) : (NULL);
  }
  return func_800007D4((cnt & 0xFFFF) * 16);
}
#else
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
  return (u8 *) func_800007D4((arg0 & 0xFFFF) * 16);
}

/* func_80010980: hands out cnt vertices (16 bytes each) for a model part (func_8000C398.c) from the pool p, or from a
 * new heap block when p is NULL. Suggested name: poolTakeVertices(pool, cnt).
 * A pool (S88, 16 bytes) is a block of vertices and its size (a, n), how many are handed out (i), and the same for
 * commands of 8 bytes (b, m, j; func_800109E8). The result is the first of the pool's next unused ones, or NULL once
 * the pool runs out (its count still grows).
 * Callers: func_8000C398, func_8000D514 and func_8000DDA4. Only the low 16 bits of cnt count. */
s32 func_80010980(S88 *p, s32 cnt)
{
  u8 *r;
  s32 t = cnt;
  u16 idx;
  if (p != NULL)
  {
    idx = p->i;
    r = (u8 *) p->a;
    r = r + (idx * 16);
    idx += t;
    p->i = idx;
    r = (p->n >= idx) ? (r) : (0);
  }
  else
  {
    r = inline_fn(t);
  }
  return (s32) r;
}
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares it */
void func_80010800(u16 *p, u8 mode);
#endif
