#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 and func_80010314 */
extern s32 func_80010314();
extern void func_800015B4(void *, s32, f32, f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001062C */
extern void func_8001062C();
#endif
extern void func_8000161C();
#ifdef TARGET_PC
extern void func_80002268(void *);
#else
extern void func_80002268();
#endif
#ifdef TARGET_PC
/* PC: the tables' entries are addresses, s32 on the N64. */
extern void *D_800507FC[];
extern void *D_80050824[];
#else
extern s32 D_800507FC[];
extern s32 D_80050824[];
#endif
extern s16 D_8005084C[];
#ifdef TARGET_PC
/* PC: port_decls.h declares D_8007B6E0, two of port.h's SceneNode; the N64's other three names are fields of theirs:
 * D_8007B6E4 the first one's child, D_8007B7C4 the second one's next and D_8007B7D0 its work. */
#else
extern char D_8007B6E0[];
extern void *D_8007B6E4;
extern s32 D_8007B7C4;
extern char *D_8007B7D0;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007B898 */
extern s32 D_8007B898;
#endif
#ifdef TARGET_PC
extern ModelPart D_8007B8A0[15];
#else
extern char D_8007B8A0[];
#endif
extern s16 D_8007D798;
#ifdef TARGET_PC
void func_8001D8EC(void)
{
  SceneNode *p;
  ModelPart *q = D_8007B8A0;
  D_8007B898 = func_80010314(q, D_800507FC[D_8007D798], D_80050824[D_8007D798], D_8005084C[D_8007D798]);
  p = D_8007B6E0;
  func_800015B4(p, 0, 0.0f, 0.0f, 0.0f);
  p++;
  D_8007B6E0[0].child = p;
  func_800015B4(p, 0, 0.0f, 0.0f, 1500.0f);
  func_8001062C(p, q, D_8007B898, 0);
  func_8000161C(p);
  D_8007B6E0[1].work->unk24 = 10000.0f;
  D_8007B6E0[1].next = NULL;
  p->parent = p - 1;
  func_80002268(p - 1);
}
#else
static inline char *inline_fn(char *arg0)
{
  return arg0 - 0xDC;
}

void func_8001D8EC(void)
{
  char *p;
  char *q = D_8007B8A0;
  D_8007B898 = func_80010314(q, D_800507FC[D_8007D798], D_80050824[D_8007D798], D_8005084C[D_8007D798]);
  p = D_8007B6E0;
  func_800015B4(p, 0, 0.0f, 0.0f, 0.0f);
 do { p += 0xDC; D_8007B6E4 = p; func_800015B4(p, 0, 0.0f, 0.0f, 1500.0f); } while (0);
  func_8001062C(p, q, D_8007B898, 0);
  func_8000161C(p);
  *((f32 *) (D_8007B7D0 + 0x24)) = 10000.0f;
  D_8007B7C4 = 0;
  *((char **) p) = p - 0xDC;
  func_80002268(inline_fn(p));
}
#endif
