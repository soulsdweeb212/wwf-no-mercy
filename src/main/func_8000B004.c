#include "common.h"

typedef struct 
{
  u16 a;
  u16 b;
} Pair;
typedef struct 
{
  Pair p[9];
  s16 n;
  char name[18];
} Ent;
typedef struct 
{
  u8 *list;
  s32 id;
} Src;
typedef struct 
{
  Pair *pp;
#ifdef TARGET_PC
  /* PC: a row of D_80047124 is four addresses (func_8000B834.c), so the three words after the first are pointers too.
   * */
  Pair *x[3];
#else
  s32 x[3];
#endif
} Tab;
extern Ent D_800A9990[12];
extern Src D_80047784[12];
extern Tab D_80047124[];
extern u16 D_8004709C[10];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047EA4 */
extern u16 *D_80047EA4;
#endif
extern char D_80069798[10][17];
void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 and func_8000AFD4 */
void func_8000AFD4(void *, s32);
void func_80007F94(void *, s32);
#endif
void func_8000B004(void)
{
  s32 k;
  Src *s = D_80047784;
  Ent *e = D_800A9990;
  s32 j;
  Pair *q;
  u16 *base;
  bzero(D_800A9990, 0x2A0);
  for (k = 0; k < 12; k++, s++, e++)
  {
    func_8000AFD4(e->name, s->id);
    for (j = 0, q = e->p; j < 9; j++)
    {
      if (s->list[j] == 0)
      {
        break;
      }
      q->b = D_80047124[s->list[j]].pp->b;
      q->a = D_80047124[s->list[j]].pp->a;
      q++;
    }

    e->n = j;
    for (; j < 9; j++)
    {
      e->p[j].b = 0;
      e->p[j].a = 0;
    }
  }
#ifdef TARGET_PC
  base = (u16 *)D_80047EA4;
#else
  base = D_80047EA4;
#endif
  for (k = 0; k < 10; k++)
  {
#ifdef TARGET_PC
    /* PC: the second argument is an address; D_80047EA4 is a byte pointer here (port_decls.h). */
    func_80007F94((u8 *)D_80069798[k], D_80047EA4 + base[D_8004709C[k]]);
#else
    func_80007F94(D_80069798[k], ((s32) D_80047EA4) + base[D_8004709C[k]]);
#endif
  }

}
