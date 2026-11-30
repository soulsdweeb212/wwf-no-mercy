#include "common.h"

typedef struct {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[0x11B];
} Obj;

extern Obj *D_8016CA20;
extern Obj *D_8016CA24[2];
extern Obj *D_8016CA2C;
extern Obj *D_8016CA30;

/* Returns 1 when any object is in use. */
u8 func_80138E10_ovl5(void) {
    s32 i;
    Obj *p;

    for (p = D_8016CA20, i = 0; i < 0x50; i++) {
        if (p->unk20 != 0x80) {
            return 1;
        }
        p++;
    }
    for (p = D_8016CA24[0], i = 0; i < 0x41; i++) {
        if (p->unk20 != 0x80) {
            return 1;
        }
        p++;
    }
    for (p = D_8016CA24[1], i = 0; i < 0x41; i++) {
        if (p->unk20 != 0x80) {
            return 1;
        }
        p++;
    }
    for (p = D_8016CA2C, i = 0; i < 0x19; i++) {
        if (p->unk20 != 0x80) {
            return 1;
        }
        p++;
    }
    for (p = D_8016CA30, i = 0; i < 3; i++) {
        if (p->unk20 != 0x80) {
            return 1;
        }
        p++;
    }
    return 0;
}
