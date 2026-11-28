#include "common.h"

typedef struct { s32 a; s32 b; } Pair;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x18 - 0x14];
    Pair e[1];
} Obj;
typedef struct {
    u8 pad0[0x78];
    Obj *obj;
    u8 pad7C[0xA6 - 0x7C];
    u16 id;
    u8 padA8[0x13C - 0xA8];
} Ent;
s32 func_800297AC(Ent *, Obj *, s32, s32, s32, s32);
s32 func_8002985C(Obj *, s32, s32, s32, s32);
extern s32 D_8008D284;
extern Ent *D_8008D290;
extern s32 D_8008D2A8;
extern Obj *D_8008D2B8;
extern Obj *D_8008D2BC;

s32 func_80027514(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Obj *obj;
    Ent *e;
    s32 i;
    s32 ret;

    if (D_8008D2BC == NULL) {
        obj = D_8008D2B8;
        if (obj == NULL) {
            D_8008D2A8 = 0;
            return 0;
        }
    } else {
        obj = D_8008D2BC;
        D_8008D2BC = NULL;
    }
    if (D_8008D2A8 == 0) {
        D_8008D2A8 = obj->f10;
    }
    if (arg3 != 0) {
        e = D_8008D290;
        for (i = 4; i < D_8008D284; i++, e++) {
            if (e->id == arg0 && e->obj == obj) {
                if (arg4 == -1) {
                    arg4 = obj->e[arg0].b;
                }
                ret = func_800297AC(e, obj, arg0, arg1, arg2, arg4);
                D_8008D2A8 = 0;
                return ret;
            }
        }
    }
    ret = func_8002985C(obj, arg0, arg1, arg2, arg4);
    D_8008D2A8 = 0;
    return ret;
}
