#include "common.h"

typedef struct { s32 a; f32 b; f32 c; s32 d; f32 e; s32 f; } Cam58;
#ifndef TARGET_PC /* on PC, a row of port_decls.h's D_80091CC0 */
typedef struct { u8 pad[0x1810]; } Obj1810;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047EB0 */
extern s16 D_80047EB0;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Obj1810 D_80091CC0[];
#endif
#ifdef TARGET_PC
/* PC: D_80097D08 names an address before the object at D_80097EC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
#define D_80097D08 ((u8 *)((uptr)&D_80097EC0 - 0x1B8))
#else
extern u8 D_80097D08[];
#endif
extern u32 D_80097EC0;
extern s8 D_800A10CC[];
extern u8 D_800A945C[];
extern s16 D_800A98C8[];
#ifdef TARGET_PC /* on PC, port.h's record, whose address takes 8 bytes */
extern FrameRecord D_80158EB0[2];
#else
extern char D_80158EB0[];
#endif
extern s32 D_80158EC0[][5];
extern u16 D_80158F10;
#ifdef TARGET_PC
/* PC: D_80158F11 is the second byte of the u16 D_80158F10, which holds its low byte on the N64. The PC has the
 * low byte first, and the compiler takes two names for two objects, so the PC takes it from the number. */
#define D_80158F11 ((u8)D_80158F10)
#else
extern u8 D_80158F11;
#endif
extern s16 D_80158F12;
#ifdef TARGET_PC
/* PC: D_80158F13 is the second byte of the s16 D_80158F12, which holds its low byte on the N64. The PC has the
 * low byte first, and the compiler takes two names for two objects, so the PC takes it from the number. */
#define D_80158F13 ((u8)D_80158F12)
#else
extern u8 D_80158F13;
#endif
#ifdef TARGET_PC /* on PC, port.h's SceneNode, whose addresses take 8 bytes each */
extern SceneNode D_80158F18;
#else
extern char D_80158F18[];
#endif
#ifdef TARGET_PC /* on PC, the floats that they are: func_8000E098 takes f32, and the N64 passes their bits */
extern f32 D_80158FF4[3];
#else
extern s32 D_80158FF4[3];
#endif
extern f32 D_80159000[3];
extern char D_8015900C[];
extern f32 D_8015901C;
extern f32 D_80159020;
extern f32 D_80159024;
extern f32 D_80159028;
extern f32 D_8015902C;
extern f32 D_80159030;
extern f32 D_80159034;
extern f32 D_80159038;
extern f32 D_8015903C;
extern f32 D_80159040;
extern f32 D_80159044;
extern f32 D_80159048;
extern f32 D_8015904C;
extern f32 D_80159050;
extern Cam58 D_80159058;
extern s16 D_80159070;
extern s16 D_80159074;
extern u16 D_80159076;
extern s16 D_801594D2;
extern s32 D_801594D8;
extern s16 D_8015961C[];
extern s16 D_8016B920[];
void func_80001340(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(void *, s32, f32, f32, f32);
#endif
void func_80002268(void *);
void func_80003044(void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000E098 */
void func_8000E098(void *, s32, s32, s32, f32, f32, f32);
#endif
void func_8000E6C0(void *, f32, f32, f32);
void func_8000E70C(void);
void func_8000FE4C(void *, s32, s32, s32, s32);
void func_80011D64(void);
void func_800140B4(s32, s16, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80014494 */
void func_80014494(s32, f32, s32);
#endif
void func_800159FC(s32, s32);
s32 func_80018258(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001B220 */
void func_8001B220(s16);
#endif
void func_800231A4(void);
void func_80023E9C(void);
void func_8002585C(void);
void func_800DDB10(u8);
void func_800DBB88(void);
void func_800E21B8(void *, void *);
void func_800E2284(void *);
void func_800E4B48(s32);
void func_800E1980(s32 arg0)
{
  u32 i;
  s16 *p;
  s16 *q;
  s32 s1;
  u16 a1;
#ifdef TARGET_PC
  SceneNode *s0;
#else
  Obj1810 *s0;
#endif
  D_80047EB0 = 0;
  func_80001340(0x1E0);
#ifdef TARGET_PC
  func_80003044(&D_80158EB0[0], &D_80158EB0[1]);
#else
  func_80003044(D_80158EB0, D_80158EB0 + 8);
#endif
  i = 0;
  func_80011D64();
  p = D_8016B920;
  D_80158F10 = 0;
  do
  {
    i++;
    if ((*p) >= 0)
    {
      D_80158F10 += 1;
    }
    p++;
  }
  while (i < 4);
  D_80159058.a = 0;
  D_80159058.d = 0;
  D_80159058.f = 0;
  D_80159058.b = 400.0f;
  D_80159058.c = 500.0f;
  D_80159058.e = 150.0f;
  func_800E2284(&D_80159058);
#ifdef TARGET_PC
  func_8000E098(&D_80158EB0[0], D_80158FF4[0], D_80158FF4[1], D_80158FF4[2],
                D_80159000[0], D_80159000[1], D_80159000[2]);
  func_8000E098(&D_80158EB0[1], D_80158FF4[0], D_80158FF4[1], D_80158FF4[2],
                D_80159000[0], D_80159000[1], D_80159000[2]);
#else
  func_8000E098(D_80158EB0, D_80158FF4[0], D_80158FF4[1], D_80158FF4[2], D_80159000[0], D_80159000[1], D_80159000[2]);
  func_8000E098(D_80158EB0 + 8, D_80158FF4[0], D_80158FF4[1], D_80158FF4[2], D_80159000[0], D_80159000[1], D_80159000[2]);
#endif
  func_8000E6C0(D_8015900C, 0.0f, 400.0f, 0.0f);
  func_8000E70C();
  D_8015901C = 0.0f;
  D_801594D2 = 0;
  D_80159070 = -1;
  D_80159024 = 0.0f;
  D_80159028 = 400.0f;
  D_8015902C = 400.0f;
  D_80159030 = 0.0f;
  D_80159034 = 0.0f;
  D_80159038 = 0.0f;
  D_8015903C = 0.0f;
  D_80159040 = 400.0f;
  D_80159044 = 400.0f;
  D_80159048 = 0.0f;
  D_8015904C = 0.0f;
  D_80159050 = 0.0f;
  D_80159020 = 16.0f;
  func_8001B220(arg0);
  func_80023E9C();
  func_8002585C();
  func_800231A4();
  i = 0;
  q = D_8016B920;
  do
  {
    a1 = *q;
    if (*q <= 0)
    {
      a1 = 1;
      D_800A98C8[i + 0x3F] = 0;
    }
    else if ((D_800A98C8[i + 0x3F] = D_8015961C[i]) < 0)
    {
      D_800A98C8[i + 0x3F] = 0;
    }
    s1 = (s16) i;
    D_80158EC0[i][0] = 0;
    D_80158EC0[i][1] = 0;
    D_80158EC0[i][2] = 0;
    D_80158EC0[i][3] = 0;
    D_80158EC0[i][4] = 0;
    func_800140B4(s1, a1, D_800A98C8[i + 0x3F]);
#ifdef TARGET_PC
    s0 = D_80091CC0[i];
#else
    s0 = &D_80091CC0[i];
#endif
    func_800E21B8(s0, D_80158EC0[i]);
    func_80002268(s0);
    func_80014494(s1, 90.0f, 0);
    D_800A10CC[i] = 0;
    if (*q < 0)
    {
      func_800159FC(s1, 0);
    }
    q++;
    i++;
  }
  while (i < 4);
  D_80158F12 = 0xFF;
#ifdef TARGET_PC
  func_800015B4(&D_80158F18, 5, 0, 0, 0);
#else
  func_800015B4(D_80158F18, 5, 0, 0, 0);
#endif
  if (D_801594D8 != 0)
  {
#ifdef TARGET_PC
    func_8000FE4C(&D_80158F18, 0, 0, 0, D_80158F13);
#else
    func_8000FE4C(D_80158F18, 0, 0, 0, D_80158F13);
#endif
  }
  else
  {
#ifdef TARGET_PC
    func_8000FE4C(&D_80158F18, 0xFF, 0xFF, 0xFF, D_80158F13);
#else
    func_8000FE4C(D_80158F18, 0xFF, 0xFF, 0xFF, D_80158F13);
#endif
  }
#ifdef TARGET_PC
  func_80002268(&D_80158F18);
#else
  func_80002268(D_80158F18);
#endif
  func_80018258();
  func_800DDB10(D_80158F11);
  func_800DBB88();
  if (D_801594D8 == 0)
  {
    D_80159076 = D_800A945C[0xE];
  }
  if ((arg0 >= 0xA) || (D_80097EC0 & 0x10000))
  {
    func_800E4B48(1);
    D_800A945C[0xE] = 1;
  }
  else if ((*(u32 *)(D_80097D08 + 0x1B8) & 0x81000) != 0x1000)
  {
    func_800E4B48(1);
    D_800A945C[0xE] = 1;
  }
  else
  {
    D_80159074 = 0;
    D_800A945C[0xE] = D_80159076;
  }
}
