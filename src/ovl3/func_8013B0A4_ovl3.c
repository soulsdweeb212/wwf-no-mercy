#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Ent;

extern Ent D_8015051C[];

Ent *func_8013B0A4_ovl3(s32 arg0) {
    Ent *p;

    for (p = D_8015051C; p->unk1 != 0; p++) {
        if (p->unk0 == arg0) {
            return p;
        }
    }
    return NULL;
}
