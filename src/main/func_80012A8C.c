#include "common.h"

typedef struct { char p0[0x24]; s16 f24; char p1[0xA]; s32 f30; s32 f34; char p2[0x88]; } Obj;
extern Obj D_80069F00[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 */
void func_80003BD0(s32 *, s32);
#endif
void func_80011340(s16, s32);
void func_80012B24(s16);

void func_80012A8C(s32 a, s32 b) {
    s32 sp[4];
    s16 i = a;
    s32 o = i * 192;
    func_80003BD0(sp, (u16)b);
    *(s32 *)((char *)&D_80069F00[0].f30 + o) = sp[0] + 4;
    *(s32 *)((char *)&D_80069F00[0].f34 + o) = sp[2] - 4;
    func_80011340(i, 1);
    *(s16 *)((char *)&D_80069F00[0].f24 + o) = b;
    func_80012B24(i);
}
