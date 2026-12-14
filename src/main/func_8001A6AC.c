#include "common.h"

#ifndef TARGET_PC /* on PC, the code uses port_decls.h's D_800A4050 */
extern char D_800A4460[];
#endif
#ifndef TARGET_PC /* on PC, D_800A8BD4 is byte 0x254 of D_800A8980's first row (port_decls.h) */
struct P
{
  u8 f;
  char pad[0x26F];
};
extern struct P D_800A8BD4[];
#endif
extern char D_800A9458[];
extern int D_800A9950;
extern int D_801594D8;
#ifndef TARGET_PC /* on PC, func_8000CAF8 is declared below, with the types of its definition */
extern int func_8000CAF8();
#endif
#ifdef TARGET_PC
void func_8000CAF8(void *, s16, s16, u8, u8, s8, s8);
#endif
void func_8001A6AC(s16 arg0)
{
  int new_var;
  if ((D_801594D8 == 0) && (D_800A9950 & 0x800))
  {
#ifdef TARGET_PC
    /* PC: D_800A4460 is D_800A4050[0][20], whose records are larger than on the N64, and 0x374 bytes before it is
     * entry [0][3]. */
    new_var = 0x1B;
    func_8000CAF8(&D_800A4050[arg0][20], 0x1A, 0xA, 0xC0, 0x20, 0, 0);
    func_8000CAF8(&D_800A4050[arg0][3], new_var, 0xB, 0xC0, 0x20, 0, 0);
    D_800A8980[arg0][0x254] |= 0x20;
#else
    func_8000CAF8(&D_800A4460[arg0 * 0x5B0], 0x1A, 0xA, 0xC0, 0x20, 0, 0);
 do { new_var = 0x1B; func_8000CAF8(&D_800A4460[(arg0 * 0x5B0) - 0x374], new_var, 0xB, 0xC0, 0x20, 0, 0); D_800A8BD4[arg0].f |= 0x20; } while (0);
#endif
    D_800A9458[arg0] = 7;
  }
}
