#include "common.h"

/* Originally func_8000176C (its address name in decompdecomp's split assembly); the name work_block_alloc comes from decompdecomp's symbol list. */

struct E
{
  s32 a;
  s32 b;
  s32 c;
  s32 pad0[(0x24 / 4) - 3];
  s32 d;
  s32 e;
  s16 f;
  s16 g;
  s32 h;
  s32 i;
  s32 pad[(0xB8 - 0x38) / 4];
};
#ifdef TARGET_PC
/* PC: the records are port.h's WorkBlock, which is larger than on the N64. */
extern WorkBlock *D_80060B90;
extern s16 D_800619B0;

WorkBlock *work_block_alloc(void)
{
  WorkBlock *p;
#else
extern struct E *D_80060B90;
extern s16 D_800619B0;

struct E *work_block_alloc(void)
{
  struct E *p;
#endif
  u8 pad[1];
  p = &D_80060B90[D_800619B0];
#ifdef TARGET_PC
  p->key = 0;
  p->node = NULL;
  p->next = NULL;
  p->unk24 = 0;
  p->unk28 = 0;
  p->vtxCount = 0;
  p->firstVtx = 0;
  p->vtx = NULL;
  p->dl = NULL;
#else
  p->a = 0;
  p->b = 0;
  p->c = 0;
  p->d = 0;
  p->e = 0;
  p->f = 0;
  p->g = 0;
  p->h = 0;
  p->i = 0;
#endif
  D_800619B0++;
  return p;
}
