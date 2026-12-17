#include "common.h"

typedef struct Rec {
    char unk0[0x15];
    char unk15[0xB];
    char unk20[0x11];
    char unk31[0x17];
    u16 unk48;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
} Rec;
typedef struct Packed {
    char unk0[0x12];
    char unk12[9];
    char unk1B[0xE];
    char unk29[4];
    char unk2D[0x17];
} Packed;

extern u8 D_800F5E50[4];

void bcopy(void *, void *, s32);
void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800082A8 and func_800083BC */
void func_800082A8(u16, u8, void *, s32 *);
void func_800083BC(void *, void *, s32);
#endif

/* func_800E299C_ovl1 - name: packCostume(packed, costume)
 *
 * The other way of unpackCostume (func_800E28C8_ovl1): packs a costume's 78-byte record into 0x44 bytes.
 */
#ifdef TARGET_PC
/* PC: port_decls.h declares the two records void *, because the callers have views of their own. */
void func_800E299C_ovl1(void *packedRecord, void *record) {
    Packed *packed = packedRecord;
    Rec *rec = record;
    s32 pos;

    pos = 0;
    bcopy(rec->unk31, packed->unk2D, 0x17);
    func_800083BC(packed->unk0, rec->unk0, 0x14);
    func_800083BC(packed->unk12, rec->unk15, 0xA);
    func_800083BC(packed->unk1B, rec->unk20, 0x10);
    bzero(packed->unk29, 4);
    func_800082A8(rec->unk48, D_800F5E50[0], packed->unk29, &pos);
    func_800082A8(rec->unk4A, D_800F5E50[1], packed->unk29, &pos);
    func_800082A8(rec->unk4B, D_800F5E50[2], packed->unk29, &pos);
    func_800082A8(rec->unk4C, D_800F5E50[3], packed->unk29, &pos);
}
#else
void func_800E299C_ovl1(Packed *packed, Rec *rec) {
    s32 pos;

    pos = 0;
    bcopy(rec->unk31, packed->unk2D, 0x17);
    func_800083BC(packed->unk0, rec->unk0, 0x14);
    func_800083BC(packed->unk12, rec->unk15, 0xA);
    func_800083BC(packed->unk1B, rec->unk20, 0x10);
    bzero(packed->unk29, 4);
    func_800082A8(rec->unk48, D_800F5E50[0], packed->unk29, &pos);
    func_800082A8(rec->unk4A, D_800F5E50[1], packed->unk29, &pos);
    func_800082A8(rec->unk4B, D_800F5E50[2], packed->unk29, &pos);
    func_800082A8(rec->unk4C, D_800F5E50[3], packed->unk29, &pos);
}
#endif
