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
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008350 and func_80008468 */
s16 func_80008350(u8, void *, s32 *);
void func_80008468(void *, void *, s32);
#endif

/* unpacks a record; the other way is func_800E299C_ovl1 */
#ifdef TARGET_PC
/* PC: port_decls.h declares the two records void *, because the callers have views of their own. */
void func_800E28C8_ovl1(void *packedRecord, void *record) {
    Packed *packed = packedRecord;
    Rec *rec = record;
    s32 pos;

    pos = 0;
    bcopy(packed->unk2D, rec->unk31, 0x17);
    func_80008468(rec->unk0, packed->unk0, 0x14);
    func_80008468(rec->unk15, packed->unk12, 0xA);
    func_80008468(rec->unk20, packed->unk1B, 0x10);
    rec->unk48 = func_80008350(D_800F5E50[0], packed->unk29, &pos);
    rec->unk4A = func_80008350(D_800F5E50[1], packed->unk29, &pos);
    rec->unk4B = func_80008350(D_800F5E50[2], packed->unk29, &pos);
    rec->unk4C = func_80008350(D_800F5E50[3], packed->unk29, &pos);
}
#else
void func_800E28C8_ovl1(Packed *packed, Rec *rec) {
    s32 pos;

    pos = 0;
    bcopy(packed->unk2D, rec->unk31, 0x17);
    func_80008468(rec->unk0, packed->unk0, 0x14);
    func_80008468(rec->unk15, packed->unk12, 0xA);
    func_80008468(rec->unk20, packed->unk1B, 0x10);
    rec->unk48 = func_80008350(D_800F5E50[0], packed->unk29, &pos);
    rec->unk4A = func_80008350(D_800F5E50[1], packed->unk29, &pos);
    rec->unk4B = func_80008350(D_800F5E50[2], packed->unk29, &pos);
    rec->unk4C = func_80008350(D_800F5E50[3], packed->unk29, &pos);
}
#endif
