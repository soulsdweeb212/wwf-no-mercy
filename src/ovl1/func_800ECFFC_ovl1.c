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
Unk800E3934 *func_800E3934_ovl1(void);
void func_800E3944_ovl1(void);
extern Unk80097EC0 D_80097EC0;

/* func_800ECFFC_ovl1 - name: saveRun()
 *
 * Keeps the run in the save and writes the save (func_800E3944_ovl1, which calls func_80004EE8): into the block at
 * +0x6D5C of the save image (func_800E3934_ovl1) it puts the current match (+0x14 of the run record, a row of
 * D_800F8FA4; 0 means no run is kept) at +0x0, the eight wrestler codes at +0x2 (the low 12 bits from +0x2C, the
 * costume from +0x3C shifted to bit 12), the low 16 bits of +0x18 at +0x12, and copies the run record's byte arrays:
 * the rows of the matches (+0x58, 0x64 bytes) to +0x14, the two kept wrestler rows (+0x44, 0x10 bytes) to +0x78,
 * +0xBC (10 bytes) to +0x88 and the bit array +0xC6 (0x31 bytes) to +0x92, the block's last byte being +0xC2. loadRun
 * (func_800ECEF0_ovl1) reads them back.
 *
 * Worth knowing:
 *   - Its callers pass an argument (0 or 1) that it does not read. func_800EEBAC_ovl1, the one that passes 1, clears
 *     the run record's +0x14 first, so the save then keeps no run.
 */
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
