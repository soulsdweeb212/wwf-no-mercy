#include "common.h"

typedef struct {
    u8 unk0;
    u8 pad1[4];
} Unk800F6B6C;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008350 */
s32 func_80008350(u8, s32, s32 *);
#endif
#ifdef TARGET_PC
/* PC: D_800F6B6C is byte 4 of D_800F6B68's first 5-byte row, inside that table, the only variable there (docs/port.md,
 * "Names inside other objects"): its rows, read from there, are this file's 5-byte Unk800F6B6C, bytes only. */
extern u8 D_800F6B68[];
#define D_800F6B6C ((Unk800F6B6C *)&D_800F6B68[4])
#else
extern Unk800F6B6C D_800F6B6C[];
#endif

/* func_800E7948_ovl1 - name: packedMoveValue(packed, index)
 *
 * Value index of packMoveValues' bit stream, without its top three bits: skips the fields before it. 0 for an index
 * of 0xB0 or more.
 */
#ifdef TARGET_PC
/* PC: the packed bytes are an address, an s32 on the N64 (port_decls.h). */
s32 func_800E7948_ovl1(u8 *packed, s32 index) {
    s32 bitPos = 0;
    s32 i;

    for (i = 0; i < 0xB0; i++) {
        if (i == index) {
            return func_80008350(D_800F6B6C[i].unk0, packed, &bitPos);
        }
        bitPos = bitPos + D_800F6B6C[i].unk0 + 3;
    }
    return 0;
}
#else
s32 func_800E7948_ovl1(s32 arg0, s32 arg1) {
    s32 sp10 = 0;
    s32 i;

    for (i = 0; i < 0xB0; i++) {
        if (i == arg1) {
            return func_80008350(D_800F6B6C[i].unk0, arg0, &sp10);
        }
        sp10 = sp10 + D_800F6B6C[i].unk0 + 3;
    }
    return 0;
}
#endif
