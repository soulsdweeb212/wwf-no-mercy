#include "common.h"

#ifndef TARGET_PC /* on PC, D_800A4074 is the address of D_800A4050's first palette field (port_decls.h) */
typedef struct
{
  u16 *p;
  u8 pad[0x30];
} Ent34;
extern Ent34 D_800A4074[][28];
#endif
extern u16 D_8005002C[];
extern u8 D_80050030[];
extern s32 D_80050034;
extern u16 D_80076D20[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 */
s32 func_80003C94(void *, s32, void *);
#endif
#ifdef TARGET_PC
/* PC: port_decls.h declares colors void *, because the callers have views of their own. */
void func_80019550(s16 arg0, void *colors, s16 arg2, s32 arg3)
{
  s8 *arg1 = colors;
#else
void func_80019550(s16 arg0, s8 *arg1, s16 arg2, s32 arg3)
{
#endif
#ifndef TARGET_PC /* on PC, the PC ignores func_80003C94's result */
  u8 sp10[0x10];
#endif
  u16 *base;
  u32 i;
  s32 j;
  u16 v;
  u16 m;
  u32 w;
  u16 *e;
  s32 c15;
#ifdef TARGET_PC
  base = D_800A4050[arg0][arg2].pal;
#else
  base = D_800A4074[arg0][arg2].p;
#endif
  if (D_80050034 != 0)
  {
#ifdef TARGET_PC
    func_80003C94(0x10F5, D_80076D20);
#else
    func_80003C94(sp10, 0x10F5, D_80076D20);
#endif
    D_80050034 = 0;
  }
  i = 0;
  do
  {
    if (arg1[i + 2] > (0 ^ 0))
    {
      for (j = arg3; ((u8) j) < (((u8) arg3) + 16); j++)
      {
#ifdef TARGET_PC
        e = base + (u8)j;
#else
        e = (u16 *)((u8)j * 2 + (u32)base);
#endif
        c15 = D_8005002C[i];
#ifdef TARGET_PC
        /* PC: the palette and the loaded rows of D_80076D20 stay in the N64's byte order (LibUltraShip's renderer reads
         * palettes big-endian). So an entry is read and written big-endian, and one copied from D_80076D20 is copied
         * as it is. */
        v = READ_BE16(&e[16]);
#else
        v = e[16];
#endif
        m = c15;
        w = v;
        if ((w & (~m)) == 0)
        {
          if (w >= 2)
          {
            if (arg1[i + 2] < 0x20)
            {
              c15 = 1;
              w = (u32) (((s32) (v & m)) >> D_80050030[i]);
              c15 = 15 - (w >> c15);
              *e = D_80076D20[(arg1[i + 2] * 16) + c15];
            }
            else
            {
#ifdef TARGET_PC
              WRITE_BE16(e, 1);
#else
              *e = 1;
#endif
            }
          }
        }
      }

    }
    i++;
  }
  while (i < 2);
}
