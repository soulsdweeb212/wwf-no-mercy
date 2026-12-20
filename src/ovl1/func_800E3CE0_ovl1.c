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
    u16 unk4;
    s8 unk6;
    s8 unk7;
} Unk800A84F8;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800082A8 */
void func_800082A8(s32, u8, s32, s32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A84F8 */
extern Unk800A84F8 D_800A84F8[];
#endif
extern u8 D_800F5E1C[];

/* func_800E3CE0_ovl1 - name: packEntries84F8(packed)
 *
 * The other way of unpackEntries84F8 (func_800E3BC4_ovl1).
 */
#ifdef TARGET_PC
/* PC: the packed entries are an address, an s32 on the N64; port_decls.h declares it void *, because each caller
 * passes bytes of its own. */
void func_800E3CE0_ovl1(void *packed) {
    Unk800A84F8 *p = D_800A84F8;
    u8 *entry;
    s32 bitPos;
    s32 i;

    for (i = 0; i < 16; i++, p++) {
        entry = (u8 *)packed + i * 5;
        bitPos = 0;
        func_800082A8(p->unk6, D_800F5E1C[0], entry, &bitPos);
        func_800082A8(p->unk7, D_800F5E1C[1], entry, &bitPos);
        func_800082A8(p->unk0, D_800F5E1C[2], entry, &bitPos);
        func_800082A8(p->unk1, D_800F5E1C[3], entry, &bitPos);
        func_800082A8(p->unk2, D_800F5E1C[4], entry, &bitPos);
        func_800082A8(p->unk4, D_800F5E1C[5], entry, &bitPos);
    }
}
#else
void func_800E3CE0_ovl1(s32 arg0) {
    Unk800A84F8 *p = D_800A84F8;
    s32 sp10;
    s32 i;

    for (i = 0; i < 16; i++, p++) {
        sp10 = 0;
        func_800082A8(p->unk6, D_800F5E1C[0], arg0 + i * 5, &sp10);
        func_800082A8(p->unk7, D_800F5E1C[1], arg0 + i * 5, &sp10);
        func_800082A8(p->unk0, D_800F5E1C[2], arg0 + i * 5, &sp10);
        func_800082A8(p->unk1, D_800F5E1C[3], arg0 + i * 5, &sp10);
        func_800082A8(p->unk2, D_800F5E1C[4], arg0 + i * 5, &sp10);
        func_800082A8(p->unk4, D_800F5E1C[5], arg0 + i * 5, &sp10);
    }
}
#endif
