#include "common.h"

typedef struct { s16 a; u8 b[2]; } E4;
void func_80018808(u8 *arg0, E4 *arg1, s16 *arg2, s8 *arg3);

typedef struct Msg { struct Msg *next; s32 f4; s16 f8; u16 fA; s32 fC; s32 f10; } Msg;
typedef struct Gl { char pad[0x1C]; s32 f1C; } Gl;
typedef struct Obj { char pad[8]; char *p8; } Obj;
extern Gl *D_80053414;
extern Msg *func_8002E648();
extern void func_8002C4E8();

void func_8002DEF0(Obj *o, s32 a);

extern u8 D_8009ED2C, D_8009ED2D, D_8009ED2E, D_8009ED2F, D_8009ED30;
extern u8 D_800A5FB4, D_800A5FB5, D_800A5FB6, D_800A5FB7, D_800A5FB8;
void func_8003C3C0(void);

typedef struct { s32 f0; s32 f4; s32 f8; char pad[0x58]; u8 f64; } Dev;
extern s32 func_80038BD0();
extern s32 __osContRamWrite();
s32 func_8003E720(Dev *d, u8 v) {
    u8 buf[32];
    s32 i;
    s32 r;
    if (v >= 3) return 5;
    for (i = 31; i >= 0; i--) buf[i] = v;
    r = __osContRamWrite(d->f4, d->f8, 0x500, buf, 0);
    if (r == 2) {
        r = func_80038BD0(d->f4, d, d->f8);
        if (r != 0) return r;
        r = __osContRamWrite(d->f4, d->f8, 0x500, buf, 0);
        if (r == 2) r = 4;
    }
    if (r == 0) d->f64 = v;
    return r;
}
