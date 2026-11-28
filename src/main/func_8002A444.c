#include "common.h"

typedef struct { s32 pad0[0x11]; s32 f44; s32 f48; u8 pad4c[0x2C]; s32 f78; s32 f7C; u8 pad80[0x1E]; s16 f9E; u8 padA0[0x10]; s16 fB0; } A0;
typedef struct { s32 pad0[0x11]; s32 f44; u8 pad48[0x30]; s32 f78; s32 f7C; u8 pad80[0xBC]; } Ent;
s32 func_8002985C(s32, s32, s32, s32, s32);
extern s32 D_8008D284;
extern Ent *D_8008D28C;

u8 *func_8002A444(A0 *a, u8 *p) {
    s32 v = *p++;
    s32 r, i;
    Ent *e;
    if (v >= 0x80) {
        v = ((v & 0x7F) << 8) + *p++;
    }
    a->f48++;
    r = func_8002985C(a->f78, v, a->f9E, a->fB0, a->f48);
    a->f48--;
    if (r != 0) {
        e = D_8008D28C;
        for (i = 0; i < D_8008D284; i++, e++) {
            if (e->f44 == r) {
                e->f44 = a->f44;
                e->f7C = a->f7C;
            }
        }
    }
    return p;
}
