#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 */
extern void func_80003BD0(s32 *, s32);
#endif
extern void func_80011340(s16, s32);
extern void func_80012B24(s16);
extern void func_80013EB0(s16, s16);
#ifndef TARGET_PC /* on PC, these are fields of D_80069F20's records (port_decls.h) */
extern s16 D_80069F24;
extern s16 D_80069F26;
extern s32 D_80069F30;
extern s32 D_80069F34;
#endif
#ifdef TARGET_PC
/* PC: the same steps on port_decls.h's AnimChannel, whose fields the N64 code names by symbols of their own, with the
 * descriptor as port.h's ResDesc. */
void func_80012994(s16 arg0, s16 arg1, s16 arg2) {
    AnimChannel *c = &D_80069F20[arg0];
    ResDesc desc;
    s32 h;

    if (arg1 != c->anim) {
        func_80013EB0(arg0, arg1);
    }
    func_80003BD0(&desc, arg1);
    h = (arg2 >> 1) * 0x62;
    c->pos = desc.start + 4 + h;
    c->remain = desc.size - (h + 4);
    func_80011340(arg0, 1);
    c->frame = -1;
    c->anim = arg1;
    func_80012B24(arg0);
}
#else
void func_80012994(s16 arg0, s16 arg1, s16 arg2)
{
  s32 sp[3];
  s32 h;
  s32 off;
  s32 a;
  s32 t;
  s32 u;
  a = arg0;
  off = (a * 3) << 6;
  if (arg1 != (*((s16 *) (((char *) (&D_80069F24)) + off))))
  {
    func_80013EB0(a, arg1);
  }
  func_80003BD0(sp, (u16) arg1);
  h = (arg2 >> 1) * 0x62;
  t = sp[0] + 4;
  *((s32 *) (((char *) (&D_80069F30)) + off)) = t + h;
  u = h + 4;
  *((s32 *) (((char *) (&D_80069F34)) + off)) = sp[2] - u;
  func_80011340(a, 1);
  *((s16 *) (((char *) (&D_80069F26)) + off)) = -1;
  *((s16 *) (((char *) (&D_80069F24)) + off)) = arg1;
  func_80012B24(a);
}
#endif
