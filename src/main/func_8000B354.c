#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
extern s32 func_800007D4();
#endif
extern void func_8000B168();
extern void func_8000B1C4();
#ifdef TARGET_PC
/* PC: bzero's definition takes an address and a length (port_decls.h declares func_8000B834 and func_8000B914). */
extern void bzero(void *, s32);
#else
extern void func_8000B834();
extern void func_8000B914();
extern void bzero();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047E98 and D_80047E9C */
extern s32 D_80047E98;
extern s32 D_80047E9C;
#endif

/* func_8000B354 - name: buildDefaultCreatedRecords()
 *
 * Allocates and fills the default records of the 0x12 wrestlers 0xB01 to 0xB12 (inferred: the created-wrestler
 * slots): D_80047E98, 0x15F0 bytes, gets four 78-byte costume records each (func_8000B834), and D_80047E9C, 0xF30
 * bytes, one 216-byte record each (func_8000B914). Both are cleared first. func_8000B168 loads what func_8000B834
 * reads (resource 1, into D_80047EA0) and func_8000B1C4 frees it afterwards.
 *
 * Worth knowing:
 *   - Called by overlay 5's func_80107200_ovl5, which also calls func_8000B468 to free the two blocks.
 */
#ifdef TARGET_PC
/* PC: the two heap blocks are pointers (s32 on the N64): D_80047E98 holds 0x48 records of 0x4E bytes, four for each
 * of 0x12 ids, and D_80047E9C 0x12 records of 0xD8 bytes (inferred from the steps). */
void func_8000B354(void) {
    u8 *record4E;  /* the next 0x4E-byte record of D_80047E98 (s3 on the N64) */
    u8 *recordD8;  /* the next 0xD8-byte record of D_80047E9C (s4) */
    s32 id;        /* 0xB01 + index (s1) */
    s32 variant;   /* 0 to 3, func_8000B834's second argument (s0) */
    s32 index;     /* 0 to 0x11 (s2) */

    record4E = func_800007D4(0x15F0);
    D_80047E98 = record4E;
    recordD8 = func_800007D4(0xF30);
    D_80047E9C = recordD8;
    bzero(D_80047E98, 0x15F0);
    bzero(D_80047E9C, 0xF30);
    func_8000B168();
    for (index = 0; index < 0x12; index++, recordD8 += 0xD8) {
        id = (index % 18) + 0xB01;
        for (variant = 0; variant < 4; variant++, record4E += 0x4E) {
            func_8000B834(id, variant, (char *)record4E);
        }
        func_8000B914(id, recordD8);
    }
    func_8000B1C4();
}
#else
void func_8000B354(void) {
    s32 s1;
    s32 s0;
    s32 s2;
    s32 s3;
    s32 s4;

    s3 = func_800007D4(0x15F0);
    D_80047E98 = s3;
    s4 = func_800007D4(0xF30);
    D_80047E9C = s4;
    bzero(D_80047E98, 0x15F0);
    bzero(D_80047E9C, 0xF30);
    func_8000B168();
    for (s2 = 0; s2 < 0x12; s2++, s4 += 0xD8) {
        s1 = (s2 % 18) + 0xB01;
        for (s0 = 0; s0 < 4; s0++, s3 += 0x4E) {
            func_8000B834(s1, s0, s3);
        }
        func_8000B914(s1, s4);
    }
    func_8000B1C4();
}
#endif
