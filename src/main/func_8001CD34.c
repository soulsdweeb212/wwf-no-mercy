#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode and WorkBlock, whose fields have other names than here, and ModelPart. */
#define SETF(n, v) ((n)->work->unk24 = (v))
typedef SceneNode N;
#define f0 parent
#define f4 child
#define f8 next
extern ModelPart D_8007BBB0[5];
extern ModelPart D_8007BCB8[15];
extern ModelPart D_8007BFC8[4];
#else
#define SETF(n, v) (*(f32 *)((n)->f14 + 0x24) = (v))
typedef struct N
{
  struct N *f0;
  struct N *f4;
  struct N *f8;
  char padC[8];
  char *f14;
  char pad18[0xDC - 0x18];
} N;
extern N D_80077ED0[];
extern char D_8007BBB0[];
extern char D_8007BCB8[];
extern char D_8007BFC8[];
#endif
#ifndef TARGET_PC /* on PC, declared below as rows of model parts */
extern char D_8007C0A0[];
extern char D_8007C1E0[];
extern char D_8007C590[];
extern char D_8007CE90[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares these as pointers */
extern s32 D_8007BBAC;
extern s32 D_8007BCB4;
extern s32 D_8007BFC4;
extern s32 D_8007C098[];
extern s32 D_8007C1D8[];
extern s32 D_8007C588[];
extern s32 D_8007CE80[];
#endif
extern s16 D_8007D798;
extern char D_800500F8[];
extern char D_80050118[];
extern char D_800501BC[];
extern char D_800501DC[];
extern char D_80050220[];
extern char D_800502AC[];
extern char D_80050780[];
extern char *D_80050160[];
extern char *D_80050188[];
extern u8 D_800501B0[];
extern char *D_800501D4[];
extern char *D_80050218[];
extern char *D_800502A4[];
extern char *D_80050330[];
extern char *D_8005078C[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 and func_80010314 */
s32 func_80010314(void *, void *, void *, u8);
void func_800015B4(void *, s32, f32, f32, f32);
#endif
void func_8000161C(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001062C */
void func_8001062C(void *, void *, s32, s32);
#endif
void func_80002268(void *);
#ifdef TARGET_PC
/* PC: the N64 code steps through these by a row's size there, 0x9C, 0x1D4 and 0x478 bytes. */
extern ModelPart D_8007C0A0[2][3];
extern ModelPart D_8007C1E0[2][9];
extern ModelPart D_8007C590[2][22];
extern ModelPart D_8007CE90[2][22];
#endif
void func_8001CD34(void)
{
  u32 i;
#ifdef TARGET_PC
  /* PC: the display list is an address, an s32 on the N64. */
  N *n;
  Gfx **p1;
  Gfx **p2;
  Gfx **p3;
  Gfx **p4;
#else
  s32 a;
  s32 b;
  s32 c;
  N *n;
  s32 *p1;
  s32 *p2;
  s32 *p3;
  s32 *p4;
#endif
  n = D_80077ED0;
  D_8007BBAC = func_80010314(D_8007BBB0, D_80050780, D_8005078C[D_8007D798], 5);
  D_8007BCB4 = func_80010314(D_8007BCB8, D_800500F8, D_80050118, 15);
  D_8007BFC4 = func_80010314(D_8007BFC8, D_80050160[D_8007D798], D_80050188[D_8007D798], D_800501B0[D_8007D798]);
  i = 0;
#ifndef TARGET_PC /* on PC, the code below indexes the rows */
  a = b = c = 0;
#endif
  loop:
  do {
#ifdef TARGET_PC
  D_8007C098[i] = func_80010314(D_8007C0A0[i], D_800501BC, D_800501D4[i], 3);
  D_8007C1D8[i] = func_80010314(D_8007C1E0[i], D_800501DC, D_80050218[i], 9);
  D_8007C588[i] = func_80010314(D_8007C590[i], D_80050220, D_800502A4[i], 0x16);
  D_8007CE80[i] = func_80010314(D_8007CE90[i], D_800502AC, D_80050330[i], 0x16);
#else
  D_8007C098[i] = func_80010314(D_8007C0A0 + a, D_800501BC, D_800501D4[i], 3);
  D_8007C1D8[i] = func_80010314(D_8007C1E0 + b, D_800501DC, D_80050218[i], 9);
  D_8007C588[i] = func_80010314(D_8007C590 + c, D_80050220, D_800502A4[i], 0x16);
  D_8007CE80[i] = func_80010314(D_8007CE90 + c, D_800502AC, D_80050330[i], 0x16);
  a += 0x9C;
  b += 0x1D4;
  c += 0x478;
#endif
  i++;
  } while (0);
  p1 = D_8007C098;
  p2 = D_8007C1D8;
  p3 = D_8007C588;
  p4 = D_8007CE80;
  if (i < 2)
  {
    goto loop; /* goto kept: as do-while (p1..p4 set after it) loop.c still hoists D_800501D4: its symbol is loaded before i << 2 (life 2), then the giv is reduced */
  }
  func_800015B4(n, 0, 0, 0, 0);
  n->f4 = n + 1;
  n = n + 1;
  func_800015B4(n, 0, 0, 0, 0);
  func_8001062C(n, D_8007BCB8, D_8007BCB4, 0);
  func_8000161C(n);
  SETF(n, 20000.0f);
  n->f8 = n + 1;
  n->f0 = D_80077ED0;
  n = n + 1;
  func_800015B4(n, 0, 0, 0, 0);
  func_8001062C(n, D_8007BFC8, D_8007BFC4, 0);
  func_8000161C(n);
  SETF(n, 40000.0f);
  n->f8 = n + 1;
  n->f0 = D_80077ED0;
  n = n + 1;
  func_800015B4(n, 0, 0, 330.0f, 0);
  func_8001062C(n, D_8007BBB0, D_8007BBAC, 0);
  func_8000161C(n);
  SETF(n, 500.0f);
  n->f8 = n + 1;
  n->f0 = D_80077ED0;
  n = n + 1;
  func_800015B4(n, 0, 0, 0, 0);
  func_8001062C(n, D_8007C0A0, *p1, 0);
  func_8000161C(n);
  SETF(n, 2500.0f);
  n->f8 = n + 1;
  n->f0 = D_80077ED0;
  n = n + 1;
  func_800015B4(n, 0, 0, 0, 0);
  func_8001062C(n, D_8007C1E0, *p2, 0);
  func_8000161C(n);
  SETF(n, 2000.0f);
  n->f8 = n + 1;
  n->f0 = D_80077ED0;
  n = n + 1;
  func_800015B4(n, 0, 0, 0, 0);
  func_8001062C(n, D_8007C590, *p3, 0);
  func_8000161C(n);
  SETF(n, 1500.0f);
  n->f8 = n + 1;
  n->f0 = D_80077ED0;
  n = n + 1;
  func_800015B4(n, 0, 0, 0, 0);
  func_8001062C(n, D_8007CE90, *p4, 0);
  func_8000161C(n);
  SETF(n, 500.0f);
  n->f8 = 0;
  n->f0 = D_80077ED0;
  func_80002268(D_80077ED0);
}
