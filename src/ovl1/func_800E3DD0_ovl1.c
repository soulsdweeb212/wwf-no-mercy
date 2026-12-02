#include "common.h"

typedef struct S80091C84 { char pad0[4]; s32 unk4; } S80091C84;
typedef struct S80097EC0 { char pad0[8]; s32 unk8; } S80097EC0;
typedef struct S800A9478 {
    char pad0[0x104];
    s32 unk104;
    char pad108[0xA];
    s16 unk112;
} S800A9478;
typedef struct S800A9FD4 { char pad0[0x70]; char unk70[4]; } S800A9FD4;
typedef struct Saved {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    char unk4[4];
    char unk8[0x30];
    char unk38[4];
} Saved;
typedef struct S800F6134 { char pad0[0x6F90]; Saved unk6F90; } S800F6134;

extern S80091C84 D_80091C84;
extern S80097EC0 D_80097EC0;
extern S800A9478 D_800A9478;
extern S800A9FD4 D_800A9FD4;
extern S800F6134 *D_800F6134;

void func_800E2838_ovl1(void *, void *);
void func_800E39EC_ovl1(void *);
void func_800E3BC4_ovl1(void *);

void func_800E3DD0_ovl1(void) {
    Saved *saved;

    D_800A9478.unk104 = D_800F6134->unk6F90.unk0;
    D_80091C84.unk4 = D_800F6134->unk6F90.unk2;
    D_800A9478.unk112 = D_800F6134->unk6F90.unk3 + 1;
    saved = &D_800F6134->unk6F90;
    if (saved->unk1 >= 8) {
        D_80097EC0.unk8 = -1;
    } else {
        D_80097EC0.unk8 = saved->unk1;
    }
    func_800E39EC_ovl1(saved->unk8);
    func_800E3BC4_ovl1(saved->unk38);
    func_800E2838_ovl1(saved->unk4, D_800A9FD4.unk70);
}
