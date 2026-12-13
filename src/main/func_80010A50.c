#include "common.h"

typedef struct Q
{
  char pad[2];
  s8 v;
} Q;
extern s32 D_80047EB8;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800698F0 */
extern u8 D_800698F0;
#endif
extern u8 D_800698F1;
extern void *D_80069EF0[4];
extern void *D_80069F00[4];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_80003C94 */
void *func_800007D4(s32);
void func_80003C94(void *, u16, void *);
#endif
void func_8000C1A8(void *, void *);
#ifdef TARGET_PC
/* PC: the same steps. The N64 code clears D_80069F00 as the second row of D_80069EF0, names the second byte of
 * D_800698F0 as a symbol of its own, and gives func_80003C94 a buffer for its result, which the PC ignores. */
void func_80010A50(s16 arg0, void *part, s16 arg2, s16 arg3) {
    Q *arg1 = part;
    u32 i;

    if (D_80047EB8 != 0) {
        for (i = 0; i < 4; i++) {
            D_80069EF0[i] = NULL;
            D_80069F00[i] = NULL;
        }
        D_80047EB8 = 0;
    }
    if (arg0 >= 0) {
        if (arg2 != 0) {
            if (D_80069EF0[arg0] == NULL) {
                D_80069EF0[arg0] = func_800007D4(0x400);
            }
            func_80003C94(arg2, D_800698F0);
            if ((D_800698F0[1] & 0x7F) != arg1->v) {
                return;
            }
            func_8000C1A8(D_80069EF0[arg0], D_800698F0);
        }
        if (arg3 != 0) {
            if (D_80069F00[arg0] == NULL) {
                D_80069F00[arg0] = func_800007D4(0x400);
            }
            func_80003C94(arg3, D_800698F0);
            if ((D_800698F0[1] & 0x7F) == arg1->v) {
                func_8000C1A8(D_80069F00[arg0], D_800698F0);
            }
        }
    }
}
#else
void func_80010A50(s16 arg0, Q *arg1, s16 arg2, s16 arg3)
{
  char sp10[16];
  char sp20[16];
  u8 *b;
  void **p;
  u32 i;
  u32 j;
  void **q;
  void **r;
  if (D_80047EB8 != 0)
  {
    i = 0;
    r = D_80069EF0;
    do
    {
      j = 0;
      q = r;
      do
      {
        *(q++) = 0;
        j++;
      }
      while (j < 4);
      i++;
      r += 4;
    }
    while (i < 2);
    D_80047EB8 = 0;
  }
  if (arg0 >= 0)
  {
    if (arg2 != 0)
    {
      if (p)
      {
        p = &D_80069EF0[arg0];
      }
      else
      {
        p = &D_80069EF0[arg0];
      }
      if ((*p) == 0)
      {
        *p = func_800007D4(0x400);
      }
      b = &D_800698F0;
      func_80003C94(sp10, arg2, b);
      if ((D_800698F1 & 0x7F) != arg1->v)
      {
        return;
      }
      func_8000C1A8(*p, b);
    }
    if (arg3 != 0)
    {
      ;
      if ((*(&D_80069F00[arg0])) == 0)
      {
        *(&D_80069F00[arg0]) = func_800007D4(0x400);
      }
      b = &D_800698F0;
      func_80003C94(sp20, arg3, b);
      if ((D_800698F1 & 0x7F) == arg1->v)
      {
        func_8000C1A8(*(&D_80069F00[arg0]), b);
      }
    }
  }
}
#endif
