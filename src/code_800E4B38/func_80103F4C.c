#include "common.h"

typedef struct Obj {
    char pad0[4];
    s32 state;
    char pad8[4];
    u16 c;
    u16 e;
    char pad10[0x14];
    s32 f24;
    char pad28[0x1a];
    s16 f42;
    char pad44[0x10];
    s16 f54;
    char pad56[0xa];
    f32 f60;
    char pad64[0x1e];
    u16 f82;
} Obj;
extern Obj *D_8015A6F0;
extern u16 D_8014D218[];
extern f64 D_801500E8;
void func_800FCEB4(int);

void func_80103F4C(void) {
    Obj *o = D_8015A6F0;
    switch (o->state) {
    case 0:
        o->c = 4;
        if (o->f82 & 0x100) {
            if (o->f42 != o->f54) {
                o->c = D_8014D218[o->f54] | 4;
            }
        }
        D_8015A6F0->state++;
        break;
    case 1:
        switch (o->f24) {
        case 2:
            if (o->f60 < D_801500E8) {
                o->e = 0xF00;
                func_800FCEB4(0x77);
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
