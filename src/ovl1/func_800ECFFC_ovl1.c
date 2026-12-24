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
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord (its unk44 covers RunRecord's unk44
 * and matchRow, which this file does not use). */
_Static_assert(offsetof(Unk80097EC0, unk14) == offsetof(RunRecord, unk14) &&
                   offsetof(Unk80097EC0, unk18) == offsetof(RunRecord, unk18) &&
                   offsetof(Unk80097EC0, unk2C) == offsetof(RunRecord, unk2C) &&
                   offsetof(Unk80097EC0, unk3C) == offsetof(RunRecord, unk3C) &&
                   offsetof(Unk80097EC0, unk44) == offsetof(RunRecord, unk44) &&
                   offsetof(Unk80097EC0, unk58) == offsetof(RunRecord, unk58) &&
                   offsetof(Unk80097EC0, unkBC) == offsetof(RunRecord, unkBC) &&
                   offsetof(Unk80097EC0, unkC6) == offsetof(RunRecord, unkC6),
               "Unk80097EC0 follows RunRecord");
#endif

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

#ifdef TARGET_PC
    /* PC: the block lies in the save image, which keeps the N64's byte order (see func_800E4540_ovl1),
     * so its 16-bit numbers are written big-endian, by WRITE_BE16, and so are the codes of the rows at +0x14 (below).
     * Overlay 5 reads them too (func_801362BC_ovl5, func_80136508_ovl5), with READ_BE16. */
    WRITE_BE16(&dst->unk0, D_80097EC0.unk14);
#else
    dst->unk0 = D_80097EC0.unk14;
#endif
    for (i = 0; i < 8; i++) {
#ifdef TARGET_PC
        /* PC: big-endian, as above. */
        u16 code = (D_80097EC0.unk2C[i & 7] & 0xFFF) | (D_80097EC0.unk3C[i & 7] << 12);

        WRITE_BE16(&dst->unk2[i], code);
#else
        dst->unk2[i] = (D_80097EC0.unk2C[i & 7] & 0xFFF) | (D_80097EC0.unk3C[i & 7] << 12);
#endif
    }
#ifdef TARGET_PC
    /* PC: big-endian, as above; the N64 stores the low 16 bits of the s32 at +0x18 (sh), and copies the rows
     * (RunMatchLog, 0x64 bytes) as they are, so their codes go in big-endian too. */
    WRITE_BE16(&dst->unk12, D_80097EC0.unk18);
    save_put_run_rows((RunMatchLog *)dst->unk14, (const RunMatchLog *)D_80097EC0.unk58);
#else
    dst->unk12 = D_80097EC0.unk18;
    bcopy(D_80097EC0.unk58, dst->unk14, 0x64);
#endif
    bcopy(D_80097EC0.unk44, dst->unk78, 0x10);
    bcopy(D_80097EC0.unkBC, dst->unk88, 0xA);
    bcopy(D_80097EC0.unkC6, dst->unk92, 0x31);
    func_800E3944_ovl1();
}
