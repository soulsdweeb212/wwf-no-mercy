#include "common.h"

#ifdef TARGET_PC
/* PC: the N64 code reaches the channel through D_80069F00[a], 0x20 bytes before D_80069F20. The channel has another
 * layout here (port_decls.h's AnimChannel), so the PC names its fields. */
void func_80011340(s16, s32);
s32 func_80036CD0(void *, void *, s32);

void func_80012B24(s16 a) {
    AnimChannel *c = &D_80069F20[a];
    s32 t;

    if (c->remain != 0) {
        func_80011340(a, 0);
        return;
    }
    if (c->busy != 0) {
        t = c->cur ^ 1;
        func_80036CD0(c->mq[t], NULL, 1);
        c->cur = t;
        c->busy = 0;
    }
}
#else
typedef struct { char p0[0x22]; u8 f22; u8 f23; char p1[0xC]; s32 f30; s32 f34; char p2[0x40]; char f78[0x18]; char p3[0x30]; } Obj;
extern Obj D_80069F00[];
void func_80011340(s16, s32);
void func_80036CD0(void *, s32, s32);

void func_80012B24(s16 a) {
    s32 t;
    if (D_80069F00[a].f34 != 0) {
        func_80011340(a, 0);
        return;
    }
    if (D_80069F00[a].f23 != 0) {
        t = D_80069F00[a].f22 ^ 1;
        func_80036CD0(&D_80069F00[a].f78[t * 24], 0, 1);
        D_80069F00[a].f22 = t;
        D_80069F00[a].f23 = 0;
    }
}
#endif
