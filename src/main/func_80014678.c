#include "common.h"

extern s16 D_80076264[];
extern u8 D_8007626C[];
extern s16 D_80076270[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80076CF8 */
extern int D_80076CF8[][2];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern char D_80091CC0[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A4050 */
extern char D_800A4050[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80071DA0 */
extern char D_80071DA0[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80070D60 and D_80070D20 */
extern char D_80070D60[];
extern char D_80070D20[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C and func_8000D3F8 */
void func_8000093C(int);
void func_8000D3F8(void *, void *);
#endif
void func_80010938(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800154E0 */
void func_800154E0(void *, void *);
#endif
void func_80014678(s16 arg0)
{
#ifdef TARGET_PC
  /* PC: the table holds addresses of heap blocks. */
  u8 *(*new_var)[2];
#else
  int (*new_var)[2];
#endif
  u32 i = 0;
#ifdef TARGET_PC
  /* PC: the records are port.h's ModelPart and SceneNode, which are larger than on the N64. */
  ModelPart *a = D_800A4050[arg0];
  SceneNode *b = D_80091CC0[arg0];
#else
  char *a = D_800A4050 + (arg0 * 0x5B0);
  char *b = D_80091CC0 + (arg0 * 0x1810);
#endif
#ifdef TARGET_PC
  u8 **p;
#else
  int *p;
#endif
  D_80076264[arg0] = -1;
  D_8007626C[arg0] = 0xFF;
  D_80076270[arg0] = -1;
  do
  {
    func_8000D3F8(b, a);
#ifdef TARGET_PC
    a++;
    i++;
    b++;
#else
    a += 0x34;
    i++;
    b += 0xDC;
#endif
  }
  while (i < 0x1C);
  new_var = D_80076CF8;
#ifdef TARGET_PC
  func_800154E0(D_80071DA0[arg0], D_80070D60[arg0]);
  func_80010938(&D_80070D20[arg0]);
#else
  func_800154E0(D_80071DA0 + (arg0 * 0x1130), D_80070D60 + (arg0 * 0x410));
  func_80010938(D_80070D20 + (arg0 * 0x10));
#endif
  i = 0;
  p = new_var[arg0];
  do
  {
#ifdef TARGET_PC
    u8 *t = *p;
#else
    int t = *p;
#endif
    i++;
    if (t != 0)
    {
      func_8000093C(t);
      *p = 0;
    }
    p++;
  }
  while (i < 2);
}
