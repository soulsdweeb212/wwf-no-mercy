#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
extern int func_8012EC5C();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF94 */
extern void func_8012EF94();
#endif
extern int D_80097EC0;
extern s16 D_80147120;
extern char D_80147A50[];
extern char D_80147E74[];
extern char D_8014B470[];
extern char D_8014B500[];
extern char D_8014B88C[];
extern char D_8014C078[];
extern char D_8014C108[];
extern char D_8014C138[];
extern char D_8014C1C8[];
extern char D_8014C1F8[];
extern char D_8014C288[];
extern char D_8014C588[];
extern void *D_80147C40;
extern void *D_8014B5DC;
extern void *D_8014C39C;
extern void *D_8014C3A0;
extern void *D_8014C3A4;
extern void *D_8014C3A8;
extern void *D_8014C3AC;
extern void *D_8014C3B0;
extern void *D_8014CACC;
extern void *D_8014CB94;
extern void *D_8014CBD0;
extern void *D_8014B5D8[];
extern void *D_8014B61C;
extern char **D_8014D06C[];
void func_8012DAF0(void)
{
  int i;
  char **p;
  char *cur;
  char *prev;
  char v1[16];
  char v2[16];
  char v3[16];
#ifdef TARGET_PC
  void *a; /* PC: addresses, which an int cannot hold on PC */
  void *b;
#else
  int a;
  int b;
#endif
  int f;
  for (i = 0; D_8014D06C[i] != 0; i++)
  {
    p = D_8014D06C[i];
    prev = 0;
    cur = *p;
    do
    {
      f = prev != 0;
      if (f)
      {
        *((char **) (prev + 0x2C)) = cur;
      }
      a = func_8012EC5C(cur, v1);
      b = func_8012EC5C(cur + 6, v2);
      func_8012EF94(a, b, func_8012EC5C(cur + 0xC, v3), cur + 0x18);
      prev = cur;
      p++;
      cur = *p;
    }
    while (cur != 0);
  }

  f = D_80097EC0;
  D_80147C40 = D_80147A50;
  D_8014CACC = D_80147E74;
  D_8014CB94 = D_8014B88C;
  D_8014B5D8[0] = D_8014B470;
  D_8014B5DC = D_8014B500;
  D_8014C39C = D_8014C1F8;
  D_8014C3A0 = D_8014C288;
  D_8014C3A4 = D_8014C078;
  D_8014C3A8 = D_8014C108;
  D_8014C3AC = D_8014C138;
  D_8014C3B0 = D_8014C1C8;
  D_8014CBD0 = D_8014C588;
  D_8014B61C = D_8014B5D8;
  f &= 0x100000;
  D_80147120 = f ? 0x1121 : 0x200;
}
