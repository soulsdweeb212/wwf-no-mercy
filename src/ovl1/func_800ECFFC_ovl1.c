#include "common.h"

typedef struct {
    u8 pad0[0x14];
    u16 unk14;
    u8 pad16[2];
    s32 unk18;
    u8 pad1C[0x10];
    u16 unk2C[8];
    u8 unk3C[8];
    u8 unk44[0x14];
    u8 unk58[0x64];
    u8 unkBC[0xA];
    u8 unkC6[0x31];
} Unk80097EC0;

typedef struct {
    u16 unk0;
    u16 unk2[8];
    s16 unk12;
    u8 unk14[0x64];
    u8 unk78[0x10];
    u8 unk88[0xA];
    u8 unk92[0x31];
} Unk800E3934;

void bcopy(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E3934_ovl1 (it returns void *) */
Unk800E3934 *func_800E3934_ovl1(void);
#endif
void func_800E3944_ovl1(void);
extern Unk80097EC0 D_80097EC0;

void func_800ECFFC_ovl1(void) {
    Unk800E3934 *dst = func_800E3934_ovl1();
    s32 i;

    dst->unk0 = D_80097EC0.unk14;
    for (i = 0; i < 8; i++) {
        dst->unk2[i] = (D_80097EC0.unk2C[i & 7] & 0xFFF) | (D_80097EC0.unk3C[i & 7] << 12);
    }
    dst->unk12 = D_80097EC0.unk18;
    bcopy(D_80097EC0.unk58, dst->unk14, 0x64);
    bcopy(D_80097EC0.unk44, dst->unk78, 0x10);
    bcopy(D_80097EC0.unkBC, dst->unk88, 0xA);
    bcopy(D_80097EC0.unkC6, dst->unk92, 0x31);
    func_800E3944_ovl1();
}
