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

void func_800ECFFC_ovl1(void) {
    Unk800E3934 *dst = func_800E3934_ovl1();
    s32 i;

#ifdef TARGET_PC
    /* PC: the block lies in the save image, which keeps the N64's byte order (see func_800E4540_ovl1),
     * so its 16-bit numbers are written big-endian, by WRITE_BE16. Overlay 5 reads them too (func_801362BC_ovl5,
     * func_80136508_ovl5), so its PC text must read them with READ_BE16; the rows at +0x14 are a byte copy of the run
     * record's and stay in the PC's order. */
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
    /* PC: big-endian, as above; the N64 stores the low 16 bits of the s32 at +0x18 (sh). */
    WRITE_BE16(&dst->unk12, D_80097EC0.unk18);
#else
    dst->unk12 = D_80097EC0.unk18;
#endif
    bcopy(D_80097EC0.unk58, dst->unk14, 0x64);
    bcopy(D_80097EC0.unk44, dst->unk78, 0x10);
    bcopy(D_80097EC0.unkBC, dst->unk88, 0xA);
    bcopy(D_80097EC0.unkC6, dst->unk92, 0x31);
    func_800E3944_ovl1();
}
