#include "common.h"

extern char D_800A4460[];
struct P
{
  u8 f;
  char pad[0x26F];
};
extern struct P D_800A8BD4[];
extern char D_800A9458[];
extern int D_800A9950;
extern int D_801594D8;
extern int func_8000CAF8();
void func_8001A6AC(s16 arg0)
{
  int new_var;
  if ((D_801594D8 == 0) && (D_800A9950 & 0x800))
  {
    func_8000CAF8(&D_800A4460[arg0 * 0x5B0], 0x1A, 0xA, 0xC0, 0x20, 0, 0);
 do { new_var = 0x1B; func_8000CAF8(&D_800A4460[(arg0 * 0x5B0) - 0x374], new_var, 0xB, 0xC0, 0x20, 0, 0); D_800A8BD4[arg0].f |= 0x20; } while (0);
    D_800A9458[arg0] = 7;
  }
}
