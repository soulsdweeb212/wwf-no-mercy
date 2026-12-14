#include "common.h"

typedef struct Obj {
    char pad0[4];
    s32 state;
    char pad8[4];
    u16 c;
    u16 e;
    char pad10[0x14];
    s32 f24;
    char pad28[0x20];
    s32 f48;
    char pad4c[0x14];
    f32 f60;
    char pad64[0x28];
    SLOT_OF(struct Obj) p8c;
} Obj;
extern Obj *D_8015A6F0;
void func_800FCEB4(int);

void func_801085D8(void) {
    Obj *o = D_8015A6F0;
    switch (o->state) {
    case 0:
        o->c = 4;
        o->state++;
        break;
    case 1:
        if (o->f24 == 2) {
            if (o->f60 < SLOT_PTR(struct Obj, o->p8c)->f60) {
                if (o->f48 == 0x30) {
                    o->e = 0xF00;
                } else {
                    o->e = 0x8000;
                    o->c = 0x8000;
                    o->state++;
                }
            }
        } else {
            func_800FCEB4(0);
        }
        break;
    case 2:
        if (o->f24 != 0x1A) {
            func_800FCEB4(0);
        }
        break;
    }
}
