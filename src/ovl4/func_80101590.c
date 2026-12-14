#include "common.h"

typedef struct 
{
  s16 id;
  u16 val;
} Ent;
typedef struct 
{
  char p0[4];
  int state;
  char p8[4];
  u16 h0C;
  u16 h0E;
  u16 h10;
  char p12[0x12];
  int f24;
  char p28[0x60];
  SLOT_OF(char) f88;
} G;
typedef struct 
{
  char p0[0x9E];
  s16 h9E;
} H;
extern G *D_8015A6F0;
extern H *D_8016B8E8;
extern s8 D_8016B718[];
extern int D_8016B580[];
extern int func_80101774();
extern int func_8012DFF4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 and func_8012E040 */
extern int func_8012E040();
extern void func_800FCEB4();
#endif
void func_80101590(void)
{
  int n;
  int i;
  G *g;
  int k;
  int one;
  Ent *e;
  Ent *p;
  u16 t;
  switch (D_8015A6F0->state)
  {
    case 0:
      n = func_80101774(&e);
      if (D_8015A6F0->f24 == 0xD)
    {
      k = D_8016B8E8->h9E;
      one = 1;
      if (D_8016B718[k] != 0)
      {
        for (p = e, i = 0; i < n; p++, i++)
        {
          if (p->id == D_8016B580[k])
          {
            D_8015A6F0->h10 = p->val;
            D_8015A6F0->state = one;
            return;
          }
        }

      }
      else
        if (func_8012E040(0x12C) != 0)
      {
        for (p = e, i = 0; i < n; p++, i++)
        {
          if ((*((u32 *) ((SLOT_PTR(char, D_8015A6F0->f88) + (p->id * 0x24)) + 0x20))) & 0x8000)
          {
            t = p->val;
            D_8015A6F0->state = one;
            D_8015A6F0->h10 = t;
            return;
          }
        }

      }
      i = func_8012DFF4() % n;
      p = e;
      g = D_8015A6F0;
      g->h10 = p[i].val;
      g->state = one;
      return;
    }
      func_800FCEB4(0);
      break;

    case 1:
      if (D_8015A6F0->f24 == 0xD)
    {
      D_8015A6F0->h0C = (D_8015A6F0->h0E = D_8015A6F0->h10);
      break;
    }

    case 2:
      func_800FCEB4(0);

      break;

  }

}
