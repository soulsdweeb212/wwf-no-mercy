#include "common.h"

typedef struct 
{
  f32 cur[3];
  f32 pos[3];
  f32 vel[3];
  f32 tgt[3];
  u8 pad30[0x7C - 0x30];
} Bone;
f32 func_8000567C(f32);
f32 func_80011270(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011324 */
f32 func_80011324(f32, f32);
#endif
void func_80012B24(s16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800135D0 */
void *func_800135D0(void *, f32 *, f32 *);
#endif
extern s8 D_80047EF8[];
extern s8 D_80047F0C[];
extern f32 D_8004800C[];
extern const f64 D_80055BF0;
#ifndef TARGET_PC /* on PC, port_decls.h's AnimChannel has the buffers */
extern u8 D_80069F22[][0xC0];
extern void *D_80069F28[][0x30];
#endif
extern Bone D_800A1130[][23];
void func_800132D8(s16 id, s32 speed)
{
  f32 pos[20][3];
#ifndef TARGET_PC /* on PC, port_decls.h's AnimChannel has the buffers */
  void *(*new_var)[0x30];
#endif
  f32 rot[20][3];
  u32 i;
  u32 j;
  s32 k;
  void *p;
  Bone *b;
  s16 r;
  s32 s = (s16) speed;
  r = s % 3;
  func_80012B24(id, s / 3);
#ifndef TARGET_PC /* on PC, port_decls.h's AnimChannel has the buffers */
  new_var = D_80069F28;
#endif
#ifdef TARGET_PC
  /* PC: the record is port_decls.h's AnimChannel, whose addresses take 8 bytes each. D_80069F22 and D_80069F28 are
   * names for fields of D_80069F20's records on the N64; the PC names the fields. */
  p = D_80069F20[id].buf[D_80069F20[id].cur];
#else
  p = new_var[id][D_80069F22[id][0]];
#endif
  for (i = 1; i < 20; i++)
  {
    p = func_800135D0(p, rot[i], pos[i]);
  }

  for (j = 1; j < 20; j++)
  {
    k = D_80047EF8[j];
    b = &D_800A1130[id][k];
    if (D_80047F0C[k] == 0)
    {
      b->pos[0] += (pos[k][0] - b->pos[0]) * D_8004800C[r];
      b->pos[1] += (pos[k][1] - b->pos[1]) * D_8004800C[r];
      b->pos[2] += (pos[k][2] - b->pos[2]) * D_8004800C[r];
    }
    rot[k][0] = func_80011324(b->cur[0], rot[k][0]);
    rot[k][1] = func_80011324(b->cur[1], rot[k][1]);
    rot[k][2] = func_80011324(b->cur[2], rot[k][2]);
    if ((func_8000567C(rot[k][0]) > D_80055BF0) || (func_8000567C(rot[k][2]) > D_80055BF0))
    {
      rot[k][0] = func_80011270(rot[k][0] + 180.0f);
      rot[k][2] = func_80011270(rot[k][2] + 180.0f);
    }
    b->cur[0] += rot[k][0] * D_8004800C[r];
    b->cur[1] += rot[k][1] * D_8004800C[r];
    b->cur[2] += rot[k][2] * D_8004800C[r];
  }

}
