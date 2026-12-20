#include "common.h"

#ifdef TARGET_PC
/* PC: the records of D_800A84F8 are port_decls.h's SaveEntry. */
typedef SaveEntry Unk800A84F8;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 pad3;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} Unk800A84F8;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008350 */
s32 func_80008350(u8, s32, s32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A84F8 */
extern Unk800A84F8 D_800A84F8[];
#endif
extern u8 D_800F5E1C[];

/* func_800E3BC4_ovl1 - name: unpackEntries84F8(packed)
 *
 * Unpacks 16 five-byte entries of bit stream into the 8-byte records of D_800A84F8: six fields with the widths of
 * D_800F5E1C; a 5-bit 0x1F in either of the first two stands for -1.
 */
#ifdef TARGET_PC
/* PC: the packed entries are an address, an s32 on the N64; port_decls.h declares it void *, because each caller
 * passes bytes of its own. */
void func_800E3BC4_ovl1(void *packed) {
    Unk800A84F8 *p = D_800A84F8;
    u8 *entry;
    s32 bitPos;
    s32 i;

    for (i = 0; i < 16; i++, p++) {
        entry = (u8 *)packed + i * 5;
        bitPos = 0;
        p->unk6 = func_80008350(D_800F5E1C[0], entry, &bitPos);
        p->unk7 = func_80008350(D_800F5E1C[1], entry, &bitPos);
        p->unk0 = func_80008350(D_800F5E1C[2], entry, &bitPos);
        p->unk1 = func_80008350(D_800F5E1C[3], entry, &bitPos);
        p->unk2 = func_80008350(D_800F5E1C[4], entry, &bitPos);
        p->unk4 = func_80008350(D_800F5E1C[5], entry, &bitPos);
        if (p->unk6 == 0x1F) {
            p->unk6 = -1;
        }
        if (p->unk7 == 0x1F) {
            p->unk7 = -1;
        }
    }
}
#else
void func_800E3BC4_ovl1(s32 arg0) {
    Unk800A84F8 *p = D_800A84F8;
    s32 sp10;
    s32 i;

    for (i = 0; i < 16; i++, p++) {
        sp10 = 0;
        p->unk6 = func_80008350(D_800F5E1C[0], arg0 + i * 5, &sp10);
        p->unk7 = func_80008350(D_800F5E1C[1], arg0 + i * 5, &sp10);
        p->unk0 = func_80008350(D_800F5E1C[2], arg0 + i * 5, &sp10);
        p->unk1 = func_80008350(D_800F5E1C[3], arg0 + i * 5, &sp10);
        p->unk2 = func_80008350(D_800F5E1C[4], arg0 + i * 5, &sp10);
        p->unk4 = func_80008350(D_800F5E1C[5], arg0 + i * 5, &sp10);
        if (p->unk6 == 0x1F) {
            p->unk6 = -1;
        }
        if (p->unk7 == 0x1F) {
            p->unk7 = -1;
        }
    }
}
#endif
