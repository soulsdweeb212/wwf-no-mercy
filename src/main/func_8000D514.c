#include "common.h"

typedef struct S_8000D514 
{
  unsigned char f0;
  unsigned char f1;
  signed char f2;
  char pad3;
  int f4;
  int f8;
  int fC;
} S;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 */
extern int func_80003C94(void *, int, void *);
#endif
extern int func_8000C02C(void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C1A8, func_80010980, func_800109E8 and D_800698F0 */
extern int func_8000C1A8(int, void *);
extern int func_80010980(int, int);
extern int func_800109E8(int, int);
extern char D_800698F0;
#endif
extern unsigned char D_800698F1;
extern unsigned char D_800698F2;
void func_8000D514(S *arg0, int arg1, int arg2)
{
  int sp10[4];
  unsigned short new_var;
  func_80003C94(sp10, arg2 & 0xFFFF, &D_800698F0);
  D_800698F1 &= 0x7F;
  arg0->f0 = 1;
  arg0->f2 = D_800698F1;
  arg0->fC = arg1;
  arg0->f1 = D_800698F2;
  if (arg0->f2 > 0)
  {
    arg0->f4 = func_80010980(arg1, arg0->f2 & 0xFFFF);
  }
  if (((signed char) arg0->f1) > 0)
  {
    new_var = (((signed char) arg0->f1) / 2) + 5;
    arg0->f8 = func_800109E8(arg0->fC, new_var & 0xFFFF);
  }
  if (arg0->f2 > 0)
  {
    func_8000C1A8(arg0->f4, &D_800698F0);
  }
  if (((signed char) arg0->f1) > 0)
  {
    func_8000C02C(arg0, &D_800698F0);
  }
}
