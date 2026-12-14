#include "common.h"

#ifdef TARGET_PC
typedef WorkBlock N; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct N
{
  s32 type;
  struct M *m;
  struct N *next;
  u8 pad[0x28];
  s32 f34;
} N;
typedef struct M
{
  u8 pad[0x10];
  s32 f10;
} M;
#endif
s32 func_800024F8(N *);
void func_80038880(void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80060BA0 */
extern N *D_80060BA0[];
#endif
extern s16 D_800619B2;
extern s16 D_800619B4;
extern u8 D_800619B8[];
extern N *D_80061D40[];
void func_800025B0(s16 arg0, unsigned char arg1, s8 arg2)
{
  N *n;
  s32 new_var;
  u8 *flag;
  u32 i = 0;
  N **pp;
  N **tbl;
#ifdef TARGET_PC
  s32 t;
#else
  s32 off;
  s32 t;
#endif
  s32 want;
  s32 pad[2];
  if (D_800619B2 != 0)
  {
    want = arg2;
    tbl = D_80061D40;
#ifdef TARGET_PC
    /* PC: where the N64 adds off to a record's address, its matrix is mtx[arg0]. */
#else
    off = (arg0 << 6) + 0x38;
#endif
    flag = D_800619B8;
#ifdef TARGET_PC
    pp = (N **)D_80060BA0;
#else
    pp = D_80060BA0;
#endif
    do
    {
      if ((*flag) == (arg1 & 0xFF))
      {
        n = *pp;
#ifdef TARGET_PC
        t = n->key;
#else
        t = n->type;
#endif
        if (t == want)
        {
          new_var = t;
          *flag = 0xFF;
          tbl[D_800619B4] = n;
          if (new_var == 1)
          {
            if (((s16) func_800024F8(n)) != 0)
            {
              for (; n != NULL; n = n->next)
              {
#ifdef TARGET_PC
                func_80038880(n->node->unk9C, n->mtx[arg0]);
#else
                func_80038880(((u8 *) n->m) + 0x9C, ((u8 *) n) + off);
#endif
              }

              D_800619B4 = ((u16) D_800619B4) + 1;
            }
          }
          else
          {
            for (; n != NULL; n = n->next)
            {
#ifdef TARGET_PC
              Gfx *v = n->node->dl;
              if (v != NULL)
              {
                n->dl = v;
              }
              func_80038880(n->node->unk9C, n->mtx[arg0]);
#else
              s32 v = n->m->f10;
              if (v != 0)
              {
                n->f34 = v;
              }
              func_80038880(((u8 *) n->m) + 0x9C, ((u8 *) n) + off);
#endif
            }

            if (i)
            {
              D_800619B4 = ((u16) D_800619B4) + 1;
            }
            else
            {
              D_800619B4 = ((u16) D_800619B4) + 1;
            }
          }
        }
      }
      flag++;
      i++;
      pp++;
    }
    while (i < ((u32) D_800619B2));
  }
}
