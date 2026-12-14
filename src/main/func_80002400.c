#include "common.h"

#ifdef TARGET_PC
typedef WorkBlock Ent; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct 
{
  char pad[0x28];
  float key;
} Ent;
#endif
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
      a = D_80060BA0;
    }
    for (i = 1; i < D_800619B2; i++)
    {
      cur = a[i];
      for (j = i; j != 0; j--)
      {
        ;
#ifdef TARGET_PC
        if (!(a[j - 1]->unk28 < cur->unk28))
#else
        if (!(a[j - 1]->key < cur->key))
#endif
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
    a = D_80060BA0;
    for (i = 1; i < D_800619B2; i++)
    {
      prev = a[i - 1];
      nxt = a[i];
#ifdef TARGET_PC
      if (prev->unk28 < nxt->unk28)
#else
      if (prev->key < nxt->key)
#endif
      {
        cur = nxt;
        a[i] = prev;
        a[i - 1] = cur;
      }
    }

  }
}
