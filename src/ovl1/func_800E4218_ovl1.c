#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1[9];
    u8 unkA[4];
} DstEntry;

typedef struct {
    u8 pad0[0x6E60];
    u8 unk6E60[0x12];
    u8 unk6E72[0x12];
    DstEntry unk6E84[15];
    u8 unk6F56;
    u8 unk6F57;
    u8 unk6F58;
} Unk800F6134;

typedef struct {
    u8 unk0;
    u8 pad1[0xD];
    u8 unkE;
    u8 unkF[0x13];
} SrcEntry;

void bzero(void *, s32);
void func_80004EE8(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800083BC and func_800E27A0_ovl1 */
void func_800083BC(void *, void *, s32);
void func_800E27A0_ovl1(u8 *, u8 *, u8);
#endif
void func_800E40B8_ovl1(u8 *, SrcEntry *);
extern SrcEntry D_800BD5A8[];
extern u8 D_800F5E24[];
extern Unk800F6134 *D_800F6134;

/* func_800E4218_ovl1 - name: saveBlock6E60(texts)
 *
 * Packs into +0x6E60 of the save image (0xF9 bytes, cleared first) two 20-char texts from texts (+0 and +0x16, as 7-bit
 * characters), its bytes 0x2C to 0x2E, and the 15 records of D_800BD5A8 (14 bytes each: a byte, a packed entry
 * func_800E40B8_ovl1, a fields record func_800E27A0_ovl1); then saves the image (func_80004EE8).
 */
void func_800E4218_ovl1(u8 *arg0) {
    Unk800F6134 *base = D_800F6134;
    DstEntry *dst;
    SrcEntry *src;
    s32 i;

    bzero(base->unk6E60, 0xF9);
    func_800083BC(base->unk6E60, arg0, 0x14);
    func_800083BC(base->unk6E72, arg0 + 0x16, 0x14);
    base->unk6F56 = arg0[0x2C];
    base->unk6F57 = arg0[0x2D];
    base->unk6F58 = arg0[0x2E];
    for (i = 0, src = D_800BD5A8, dst = base->unk6E84; i < 15; i++, dst++, src++) {
        dst->unk0 = src->unk0;
        func_800E27A0_ovl1(dst->unkA, src->unkF, D_800F5E24[src->unkE]);
        func_800E40B8_ovl1(dst->unk1, src);
    }
    func_80004EE8();
}
