#include "common.h"

typedef struct {
    u8 unk0[0xC];
} Unk800F5E78;

void bcopy(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E2838_ovl1 */
void func_800E2838_ovl1(u8 *);
#endif
extern Unk800F5E78 D_800F5E78[];
extern u8 *D_800F6134;

/* func_800E2B44_ovl1 - name: getFieldsRecord(index, fields)
 *
 * Fills fields (12 bytes) with record number index: from 0x4B on, the saved record index - 0x4B, unpacked from 4 bytes
 * at +0x6E28 of the save image (func_800E2838_ovl1), its byte 0 then set to that number; below 0x4B, a copy of the
 * built-in record D_800F5E78[index].
 *
 * Worth knowing:
 *   - The N64 C passes func_800E2838_ovl1 one argument; the second, fields, stays in a1.
 */
#ifdef TARGET_PC
/* PC: the N64 call of func_800E2838_ovl1 names one argument and passes arg1 as the second, left in a1 (asm: nothing
 * before the jal writes a1). The PC passes it by name. */
void func_800E2B44_ovl1(s32 arg0, u8 *arg1) {
    u8 *packed;

    if (arg0 >= 0x4B) {
        arg0 -= 0x4B;
        packed = D_800F6134 + (arg0 * 4 + 0x6E28);
        func_800E2838_ovl1(packed, arg1);
        *arg1 = arg0;
    } else {
        bcopy(&D_800F5E78[arg0], arg1, 0xC);
    }
}
#else
void func_800E2B44_ovl1(s32 arg0, u8 *arg1) {
    if (arg0 >= 0x4B) {
        arg0 -= 0x4B;
        func_800E2838_ovl1(D_800F6134 + (arg0 * 4 + 0x6E28));
        *arg1 = arg0;
    } else {
        bcopy(&D_800F5E78[arg0], arg1, 0xC);
    }
}
#endif
