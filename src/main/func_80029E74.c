#include "common.h"

typedef struct Ent {
    u8 pad0[0x74];
    s32 id;
    u8 pad78[0x24];
    s16 unk9C;
    u8 pad9E[0xA];
    s16 unkA8;
    u8 padAA[0x13C - 0xAA];
} Ent;
typedef struct Obj {
    u8 pad0[0x74];
    s32 id;
    s32 unk78;
    u8 pad7C[0x1C];
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
} Obj;
extern s32 D_8008D284;
extern Ent *D_8008D28C;
extern s32 D_8008D294;

u8 *func_80029E74(Obj *arg0, u8 *arg1) {
    s32 a;
    s32 b;
    s32 i;
    Ent *e;

    a = (*arg1 * 0x6000 / 120) / D_8008D294;
    b = (a * arg0->unk98) >> 7;
    arg1++;
    if (arg0->unk78 != 0) {
        arg0->unk9C = a;
    } else {
        e = D_8008D28C;
        for (i = 0; i < D_8008D284; i++, e++) {
            if (e->id == arg0->id) {
                e->unkA8 = a;
                e->unk9C = b;
            }
        }
    }
    return arg1;
}
