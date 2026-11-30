#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 n;
} Move;

typedef struct {
    u8 pad0[0xE0];
    s16 unkE0;
    s16 unkE2;
} Unk80118C2C;

typedef struct {
    u8 unk0;
    s8 unk1;
} Unk8016CDB8;

extern Move D_801311B4[];
extern Unk8016CDB8 *D_8016CDB8;

void func_80118C2C_ovl2(Unk80118C2C *arg0, s32 arg1) {
    Move *p;

    for (p = D_801311B4; p->n != 0; p++) {
        if (p->unk0 == D_8016CDB8->unk0 && p->unk1 == D_8016CDB8->unk1) {
            if (arg1 < p->n) {
                arg0->unkE0 = p->x0 + (p->x1 - p->x0) * arg1 / p->n;
                arg0->unkE2 = p->y0 + (p->y1 - p->y0) * arg1 / p->n;
            } else {
                arg0->unkE0 = p->x1;
                arg0->unkE2 = p->y1;
            }
            break;
        }
    }
}
