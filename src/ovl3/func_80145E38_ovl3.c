#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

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
extern Game D_800A9478;
s32 func_80145D98_ovl3(void);
s32 func_80145B2C_ovl3(u16 *, s32);
void func_80145504_ovl3(s32 *, s32 *, s32);

s32 func_80145E38_ovl3(void) {
    s32 points[16];
    s32 ids[16];
    u16 results[0x78];
    s32 ret = 0;
    s32 i;
    s32 best;
    s32 top;

    if (func_80145D98_ovl3() != 0) {
#ifdef TARGET_PC
        /* PC: the rows' unk2 from D_800A84F8, then 0 for the rows behind it (above). */
        for (i = 0; i < MENU_RESULT_SAVED_ROWS; i++) {
            results[i] = D_800A84F8[i].unk2;
        }
        for (; i < 0x78; i++) {
            results[i] = 0;
        }
#else
        for (i = 0; i < 0x78; i++) {
            results[i] = D_800A84F0.unk8[i].unk2;
        }
#endif
        ret = func_80145B2C_ovl3(results, 0);
        if (ret != 0) {
            ret |= (((1 << (D_800A9478.unk112 + 1)) - 1) & ~ret) << 16;
        } else {
            ret = func_80145B2C_ovl3(results, 1) << 16;
        }
    } else {
        func_80145504_ovl3(ids, points, D_800A9478.unk112);
        best = 0;
        top = points[0];
        for (i = 0; i < D_800A9478.unk112; i++) {
            if (points[i] >= top) {
                ret |= 1 << ids[i];
            } else if (points[i] >= best) {
                best = points[i];
                ret |= 1 << (ids[i] + 16);
            }
        }
    }
    return ret;
}
