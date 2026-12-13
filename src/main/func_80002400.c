#include "common.h"

typedef struct 
{
  char pad[0x28];
  float key;
} Ent;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80060BA0 */
extern Ent *D_80060BA0[];
#endif
extern short D_800619B2;
void func_80002400(short arg0)
{
  Ent **a;
  Ent *cur;
  Ent *prev;
  Ent *nxt;
  int j;
  unsigned i;
  if (arg0)
  {
    if (1)
    {
#ifdef TARGET_PC
      a = (Ent **)D_80060BA0; /* PC: the entries are addresses of this file's records. */
#else
      a = D_80060BA0;
#endif
    }
    for (i = 1; i < D_800619B2; i++)
    {
      cur = a[i];
      for (j = i; j != 0; j--)
      {
        ;
        if (!(a[j - 1]->key < cur->key))
        {
          break;
        }
        a[j] = a[j - 1];
      }

      a[j] = cur;
    }

  }
  else
  {
#ifdef TARGET_PC
    a = (Ent **)D_80060BA0; /* PC: the entries are addresses of this file's records. */
#else
    a = D_80060BA0;
#endif
    for (i = 1; i < D_800619B2; i++)
    {
      prev = a[i - 1];
      nxt = a[i];
      if (prev->key < nxt->key)
      {
        cur = nxt;
        a[i] = prev;
        a[i - 1] = cur;
      }
    }

  }
}
