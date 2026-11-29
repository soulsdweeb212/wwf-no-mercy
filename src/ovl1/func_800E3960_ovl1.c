#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Unk6F90;

typedef struct {
    u8 pad0[0x6F90];
    Unk6F90 unk6F90;
} Unk800F6134;

extern s32 D_80091C88;
extern s32 D_80097EC8;
extern s32 D_800A957C;
extern s16 D_800A958A;
extern Unk800F6134 *D_800F6134;

u8 func_800E3960_ovl1(void) {
    Unk800F6134 *p = D_800F6134;
    Unk6F90 *q;

    D_800A957C = p->unk6F90.unk0;
    D_80091C88 = p->unk6F90.unk2;
    D_800A958A = p->unk6F90.unk3 + 1;
    q = &p->unk6F90;
    if (p->unk6F90.unk1 >= 8) {
        D_80097EC8 = -1;
    } else {
        D_80097EC8 = p->unk6F90.unk1;
    }
    return q->unk0;
}
