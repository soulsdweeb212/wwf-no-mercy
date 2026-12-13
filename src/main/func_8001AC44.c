#include "common.h"

typedef struct Looks {
    s8 unk0;
    s8 unk1;
    char pad2;
    s8 unk3;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    s8 unk7;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    s8 unkB;
    s8 unkC;
    char padD[2];
    s8 unkF;
    char pad10[2];
    s8 unk12;
    s8 unk13;
    char pad14;
    s8 unk15;
    char pad16[2];
    s8 unk18;
    char pad19[2];
    s8 unk1B;
    char pad1C[2];
    s8 unk1E;
    s8 unk1F;
    char pad20;
    s8 unk21;
    s8 unk22;
    char pad23;
    s8 unk24;
    s8 unk25;
    char pad26;
    s8 unk27;
    s8 unk28;
    char pad29;
    s8 unk2A;
    s8 unk2B;
    char pad2C;
    s8 unk2D;
    s8 unk2E;
    char pad2F;
    s8 unk30;
    s8 unk31;
    s8 unk32;
    s8 unk33;
    char pad34[2];
    s8 unk36;
    s8 unk37;
    char pad38;
    s8 unk39;
    char pad3A[2];
    s8 unk3C;
} Looks;
typedef struct Bits {
    u8 *buf;
    u8 size;
    u8 bit;
    u16 pos;
} Bits;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800266D0 */
void func_800266D0(Bits *, u8 *, u8);
#endif
u32 func_80026798(Bits *, u32);

/* unpacks a set of looks, 0x17 bytes of bit fields */
#ifdef TARGET_PC
/* PC: port_decls.h declares the record void *, because the callers have views of their own. */
void func_8001AC44(u8 *packed, void *dst) {
    Looks *looks = dst;
    Bits bits;
#else
void func_8001AC44(u8 *packed, Looks *looks) {
    Bits bits;
#endif

    func_800266D0(&bits, packed, 0x17);
    looks->unk0 = func_80026798(&bits, 5);
    looks->unk1 = func_80026798(&bits, 3);
    looks->unk3 = func_80026798(&bits, 7);
    looks->unk4 = func_80026798(&bits, 5);
    looks->unk5 = func_80026798(&bits, 5);
    looks->unk6 = func_80026798(&bits, 7);
    looks->unk7 = func_80026798(&bits, 5);
    looks->unk8 = func_80026798(&bits, 5);
    looks->unk9 = func_80026798(&bits, 5);
    looks->unkA = func_80026798(&bits, 5);
    looks->unkB = func_80026798(&bits, 5);
    looks->unkC = func_80026798(&bits, 4);
    looks->unkF = func_80026798(&bits, 7);
    looks->unk12 = func_80026798(&bits, 5);
    looks->unk13 = func_80026798(&bits, 3);
    looks->unk15 = func_80026798(&bits, 6);
    looks->unk18 = func_80026798(&bits, 5);
    looks->unk1B = func_80026798(&bits, 5);
    looks->unk1E = func_80026798(&bits, 3);
    looks->unk1F = func_80026798(&bits, 5);
    looks->unk21 = func_80026798(&bits, 3);
    looks->unk22 = func_80026798(&bits, 5);
    looks->unk24 = func_80026798(&bits, 3);
    looks->unk25 = func_80026798(&bits, 5);
    looks->unk27 = func_80026798(&bits, 3);
    looks->unk28 = func_80026798(&bits, 5);
    looks->unk2A = func_80026798(&bits, 4);
    looks->unk2B = func_80026798(&bits, 5);
    looks->unk2D = func_80026798(&bits, 4);
    looks->unk2E = func_80026798(&bits, 5);
    looks->unk30 = func_80026798(&bits, 6);
    looks->unk31 = func_80026798(&bits, 5);
    looks->unk32 = func_80026798(&bits, 5);
    looks->unk33 = func_80026798(&bits, 5);
    looks->unk36 = func_80026798(&bits, 3);
    looks->unk37 = func_80026798(&bits, 5);
    looks->unk39 = func_80026798(&bits, 5);
    looks->unk3C = func_80026798(&bits, 7);
}
