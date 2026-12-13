#include "common.h"

typedef struct Pair_80142CB4 
{
  s32 id;
  f32 d;
} Pair;
typedef struct 
{
  s32 f0;
  s32 f4;
  u8 pad8[0x18];
  u16 f20;
  u8 pad22[0x22];
  u8 f44[0x70];
} Ent;
extern Ent D_8016AE10[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(s32, void *);
#endif
#ifdef TARGET_PC
/* PC: arg0 is the address of a vector, which an s32 cannot hold on PC. */
void func_80142CB4(void *arg0, void *list)
{
  Pair *arg1 = list;
#else
void func_80142CB4(s32 arg0, Pair *arg1)
{
#endif
  Pair tmp;
  int new_var2;
  Ent *e;
  s32 i;
  int new_var;
  s32 j;
  s32 n;
  new_var = 7;
  new_var2 = -1;
  for (i = new_var; i >= 0; i--)
  {
    arg1[i].id = new_var2;
  }

  n = 0;
  for (i = 0; i < 7; i++)
  {
    e = &D_8016AE10[i];
    if (e->f4 != (-1))
    {
      if (e->f20 & 4)
      {
        if (!(e->f20 & 0x4000))
        {
          arg1[n].id = i;
          arg1[n].d = func_8012EA74(arg0, e->f44);
          n++;
        }
      }
    }
  }

  for (i = 0; i < (n - 1); i++)
  {
    for (j = i + 1; j < n; j++)
    {
      if (arg1[i].d > arg1[j].d)
      {
        tmp = arg1[j];
        arg1[j] = arg1[i];
        arg1[i] = tmp;
      }
    }

  }

}
