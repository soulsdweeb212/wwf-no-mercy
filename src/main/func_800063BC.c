/* func_800063BC: unpacks a bit-packed 31-byte record into the 0x40-byte form that the overlay 4 notes call Looks.
 * Suggested name: unpackLooks(dst, src).
 *
 *     bits_read(0, 0, 0);                    resets the bit cursor (D_80063554 the byte, D_80063556 the bit)
 *     dst->unk0 = bits_read(src, 3, 1);  dst->unk1 = bits_read(src, 4, 1);  ...  dst->unk3E = bits_read(src, 4, 1);
 *
 * 49 fields, read most significant bit first, 247 bits in all: 3 to 6 bits for each s8 field from +0x00 to +0x27 and
 * +0x30 to +0x33, 9 bits for the s16 at +0x1C and +0x20, 12 bits for the s16 at +0x28 to +0x2E, 32 bits for +0x34,
 * 1 bit for +0x38 and +0x3C, 4 bits for +0x3E. notes/facts_ovl4/c3.md describes the record: one per man at
 * D_8009FE70 + 8 + man * 0x40, +0x2E an s16 id, +0x34 flags with the weight class in 0x400, 0x800 and 0x1000; that it
 * describes a wrestler's looks is the notes' reading, not checked here. Callers: func_8013CAF0 (overlay 4) loads a
 * resource into a 256-byte buffer and unpacks it for a man; func_8013CB38 (overlay 4) declares one parameter, but
 * the second argument of its own callers is still in a1 when it calls this, so that is the source; func_800078B8
 * unpacks into a local record and turns it into 0x37 s16 values. */
#include "common.h"

typedef struct Cfg {
    s8 unk0;
    s8 unk1;
    s8 unk2;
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
    s8 unkD;
    s8 unkE;
    s8 unkF;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    s8 unk18;
    s8 unk19;
    s8 unk1A;
    char pad1B;
    s16 unk1C;
    s8 unk1E;
    s8 unk1F;
    s16 unk20;
    s8 unk22;
    s8 unk23;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s8 unk30;
    s8 unk31;
    s8 unk32;
    s8 unk33;
    u32 unk34;
    u32 unk38;
    s16 unk3C;
    s8 unk3E;
} Cfg;

u64 bits_read(u8 *, int, int);

#ifdef TARGET_PC
/* PC: arg1 is the address of the packed bytes, an s32 on the N64. port_decls.h declares the record void *, because
 * the callers have views of their own. */
void func_800063BC(void *dst, u8 *arg1) {
    Cfg *cfg = dst;
#else
void func_800063BC(Cfg *cfg, s32 arg1) {
#endif
    bits_read(0, 0, 0);
    cfg->unk0 = bits_read(arg1, 3, 1);
    cfg->unk1 = bits_read(arg1, 4, 1);
    cfg->unk2 = bits_read(arg1, 3, 1);
    cfg->unk3 = bits_read(arg1, 4, 1);
    cfg->unk4 = bits_read(arg1, 4, 1);
    cfg->unk5 = bits_read(arg1, 3, 1);
    cfg->unk6 = bits_read(arg1, 3, 1);
    cfg->unk7 = bits_read(arg1, 3, 1);
    cfg->unk8 = bits_read(arg1, 5, 1);
    cfg->unk9 = bits_read(arg1, 6, 1);
    cfg->unkA = bits_read(arg1, 4, 1);
    cfg->unkB = bits_read(arg1, 4, 1);
    cfg->unkC = bits_read(arg1, 4, 1);
    cfg->unkD = bits_read(arg1, 4, 1);
    cfg->unkE = bits_read(arg1, 4, 1);
    cfg->unkF = bits_read(arg1, 4, 1);
    cfg->unk10 = bits_read(arg1, 4, 1);
    cfg->unk11 = bits_read(arg1, 4, 1);
    cfg->unk12 = bits_read(arg1, 4, 1);
    cfg->unk13 = bits_read(arg1, 4, 1);
    cfg->unk14 = bits_read(arg1, 3, 1);
    cfg->unk15 = bits_read(arg1, 5, 1);
    cfg->unk16 = bits_read(arg1, 3, 1);
    cfg->unk17 = bits_read(arg1, 3, 1);
    cfg->unk18 = bits_read(arg1, 4, 1);
    cfg->unk19 = bits_read(arg1, 3, 1);
    cfg->unk1A = bits_read(arg1, 3, 1);
    cfg->unk1C = bits_read(arg1, 9, 1);
    cfg->unk1E = bits_read(arg1, 4, 1);
    cfg->unk1F = bits_read(arg1, 4, 1);
    cfg->unk20 = bits_read(arg1, 9, 1);
    cfg->unk22 = bits_read(arg1, 4, 1);
    cfg->unk23 = bits_read(arg1, 3, 1);
    cfg->unk24 = bits_read(arg1, 3, 1);
    cfg->unk25 = bits_read(arg1, 4, 1);
    cfg->unk26 = bits_read(arg1, 4, 1);
    cfg->unk27 = bits_read(arg1, 3, 1);
    cfg->unk28 = bits_read(arg1, 0xC, 1);
    cfg->unk2A = bits_read(arg1, 0xC, 1);
    cfg->unk2C = bits_read(arg1, 0xC, 1);
    cfg->unk2E = bits_read(arg1, 0xC, 1);
    cfg->unk30 = bits_read(arg1, 3, 1);
    cfg->unk31 = bits_read(arg1, 3, 1);
    cfg->unk32 = bits_read(arg1, 3, 1);
    cfg->unk33 = bits_read(arg1, 3, 1);
    cfg->unk34 = bits_read(arg1, 0x20, 1);
    cfg->unk38 = bits_read(arg1, 1, 1);
    cfg->unk3C = bits_read(arg1, 1, 1);
    cfg->unk3E = bits_read(arg1, 4, 1);
}
