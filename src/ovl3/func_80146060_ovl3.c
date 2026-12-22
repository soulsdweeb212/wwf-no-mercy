#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3[5];
} Res;

typedef struct {
    u8 pad0[8];
    Res unk8[0x78];
} Results;

#ifdef TARGET_PC
/* PC: the rows at D_800A84F0 + 8 are the main program's SaveEntry D_800A84F8[16] (port_decls.h), and only those 16
 * are a variable. The N64 reads 0x78 rows from there: rows 16 to 69 lie in memory that no code names or writes (0 from
 * the zeroed memory, inferred), rows 70 and up over D_800A872C and the variables after it. On the PC rows 16 and up are
 * read as 0 (inferred: what the N64 finds there for rows 16 to 69). */
#define MENU_RESULT_SAVED_ROWS 16 /* the rows of D_800A84F8 */
#else
extern Results D_800A84F0;
#endif
s32 func_801458B4_ovl3(u16 *, s32, s32, s32);
s32 func_80145B2C_ovl3(u16 *, s32);

/* n is never set: the ROM reads an uninitialised register */
s32 func_80146060_ovl3(s32 arg0, s32 arg1) {
    u16 results[0x78];
    s32 i;
    s32 n;
    s32 ret;

#ifdef TARGET_PC
    /* PC: D_800A84F8, as above. The N64 reads n from a register that nothing here sets; on the PC n is 0 (as the port's
     * -ftrivial-auto-var-init=zero would make it), set here so that the compilers see it. */
    n = 0;
    if (D_800A84F8[n].unk2 != 0) {
        return 0;
    }
    /* PC: the rows' unk2 from D_800A84F8, then 0 for the rows behind it (above). */
    for (i = 0; i < MENU_RESULT_SAVED_ROWS; i++) {
        results[i] = D_800A84F8[i].unk2;
    }
    for (; i < 0x78; i++) {
        results[i] = 0;
    }
#else
    if (D_800A84F0.unk8[n].unk2 != 0) {
        return 0;
    }
    for (i = 0; i < 0x78; i++) {
        results[i] = D_800A84F0.unk8[i].unk2;
    }
#endif
    func_801458B4_ovl3(results, arg0, arg1, 0);
    ret = func_80145B2C_ovl3(results, 0);
    ret |= (func_80145B2C_ovl3(results, 1) & 0xFF) << 8;
    results[n] = 0;
    func_801458B4_ovl3(results, arg0, arg1, 1);
    ret |= (func_80145B2C_ovl3(results, 0) & 0xFF) << 16;
    ret |= func_80145B2C_ovl3(results, 1) << 24;
    return ret;
}
