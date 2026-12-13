#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 code reaches the channel through D_80069F00[a], 0x20 bytes before D_80069F20. The channel has another
 * layout here (port_decls.h's AnimChannel), so the PC names its fields. */
void func_80011340(s16, s32);
void func_80012B24(s16);

void func_80012A8C(s32 a, s32 b) {
    s16 i = a;
    AnimChannel *c = &D_80069F20[i];
    ResDesc desc;

    func_80003BD0(&desc, (u16)b);
    c->pos = desc.start + 4;
    c->remain = desc.size - 4;
    func_80011340(i, 1);
    c->anim = b;
    func_80012B24(i);
}
#else
typedef struct { char p0[0x24]; s16 f24; char p1[0xA]; s32 f30; s32 f34; char p2[0x88]; } Obj;
extern Obj D_80069F00[];
void func_80003BD0(s32 *, s32);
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
#endif
