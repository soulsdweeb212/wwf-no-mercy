#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode. The code uses D_80084B58 (port_decls.h), whose entry 1 D_80084C34 is. */
typedef SceneNode E;
#define m local
#else
typedef struct { u8 pad[0x1C]; u8 m[0xC0]; } E;
extern E D_80084C34[];
#endif
extern f32 D_80089030;
extern u16 D_80089034;
extern u8 D_80089036;
extern s8 D_80089037;
void func_80010E50(void *, f32, f32, f32);
void func_80038900(void *, void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038AC0 */
void func_80038AC0(void *, f32, f32, f32);
#endif
void func_800256D8(void)
{
  E *o;
  char sp10[0x40];
  u8 new_var;
  if (D_80089034 != 0)
  {
    new_var = D_80089036;
    D_80089030 -= D_80089030 / ((f32) new_var);
  }
  else
  {
    D_80089030 += (9.5f - D_80089030) / ((f32) D_80089036);
  }
#ifdef TARGET_PC
  o = &D_80084B58[1];
#else
  o = D_80084C34;
#endif
  func_80010E50(sp10, D_80089030, 0, 0);
  func_80038AC0(o->m, 0, 0, 126.0f);
  func_80038900(sp10, o->m, o->m);
  o++;
  func_80010E50(sp10, -D_80089030, 0, 180.0f);
  func_80038AC0(o->m, 0, 0, 126.0f);
  func_80038900(sp10, o->m, o->m);
  D_80089036--;
  if (D_80089036 == 0)
  {
    D_80089037 = 0;
  }
}
