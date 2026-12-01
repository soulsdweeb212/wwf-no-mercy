#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Ent;

extern Ent D_8015051C[];
extern s32 D_800A4038;

s32 func_8000AE78(s32);

Ent *func_8013B0E4_ovl3(void) {
    Ent *p = D_8015051C;
    s32 n = func_8000AE78(D_800A4038);

    for (; p->unk1 != 0; p++) {
        if (p->unk1 == n) {
            return p;
        }
    }
    return NULL;
}
