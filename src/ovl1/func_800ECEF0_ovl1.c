#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 pad12[2];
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
    u16 unk12;
    u8 unk14[0x64];
    u8 unk78[0x10];
    u8 unk88[0xA];
    u8 unk92[0x31];
} Unk800E3934;

void bcopy(void *, void *, s32);
Unk800E3934 *func_800E3934_ovl1(void);
u32 func_800ECDCC_ovl1(u16);
extern Unk80097EC0 D_80097EC0;

/* func_800ECEF0_ovl1 - name: loadRun()
 *
 * Copies the run kept in the save (func_800E3934_ovl1's block, written by saveRun, func_800ECFFC_ovl1) into
 * D_80097EC0: when its current match (the block's first u16, a row of D_800F8FA4; 0 means no run is kept) is not 0,
 * that match (+0x14), the run's row and the match's number in it (+0x11, and +0x10 counted from 1; func_800ECDCC_ovl1
 * gives both), the eight wrestler codes (+0x2C, +0x3C), +0x18 and three byte arrays; always the 0x31 bytes at +0xC6.
 * Returns the match.
 */
u16 func_800ECEF0_ovl1(void) {
    Unk800E3934 *src = func_800E3934_ovl1();
    s32 i;

    if (src->unk0 != 0) {
        D_80097EC0.unk14 = src->unk0;
        i = func_800ECDCC_ovl1(src->unk0);
        D_80097EC0.unk11 = ((u32) i >> 4) & 0xF;
        D_80097EC0.unk10 = (i & 0xF) + 1;
        for (i = 0; i < 8; i++) {
            D_80097EC0.unk2C[i] = src->unk2[i] & 0xFFF;
            D_80097EC0.unk3C[i] = (src->unk2[i] >> 12) & 3;
        }
        D_80097EC0.unk18 = src->unk12;
        bcopy(src->unk14, D_80097EC0.unk58, 0x64);
        bcopy(src->unk78, D_80097EC0.unk44, 0x10);
        bcopy(src->unk88, D_80097EC0.unkBC, 0xA);
    }
    bcopy(src->unk92, D_80097EC0.unkC6, 0x31);
    return src->unk0;
}
