#include "common.h"

typedef struct {
    s32 n;
    f32 x, y, unkC, unk10;
} Arg;

#ifdef TARGET_PC
/* PC: the list is port_decls.h's ScrollList, which port_decls.h declares D_8016D8A0 with. */
typedef ScrollList List;
#else
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 rows;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 width;
    /* 0x14 */ s32 rowHeight;
    /* 0x18 */ s32 first;
    /* 0x1C */ s32 barX;
    /* 0x20 */ s32 barY;
    /* 0x24 */ s32 barWidth;
    /* 0x28 */ s32 barHeight;
    /* 0x2C */ void *arg;
    /* 0x30 */ s32 (*draw)(s32, s32, void *);
} List;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares D_8016D8A0 */
extern List D_8016D8A0;
#endif
extern s32 D_8016D8D4;
extern s32 D_8016D8D8;
extern s32 D_8016D8DC;
extern s32 D_8016D8E0;
extern u8 D_8016D8E9[];

void func_800030F4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
void func_80145994_ovl5(void);

/* Next page of the list; on the last page to its end. */
void func_801463FC_ovl5(void) {
    Arg arg;
    s32 i;
    s32 row, n, cur;

    func_800030F4();
    for (i = 0; i < D_8016D8A0.rows; i++) {
        if (D_8016D8DC == D_8016D8A0.count - 1) {
            break;
        }
        D_8016D8DC++;
        D_8016D8D4++;
        D_8016D8D8++;
    }
    if (i == 0) {
        if (D_8016D8A0.count >= 2) {
            row = D_8016D8D4 - D_8016D8D8;
            n = D_8016D8A0.rows - D_8016D8E0;
            if (row < n + 1) {
                row += D_8016D8E0;
            } else {
                row -= n + 1;
            }
            func_801409D4_ovl5(2, row, 0x23, 0, D_8016D8E9[row], 1);
            D_8016D8D4 = D_8016D8A0.count - 2;
            func_80145994_ovl5();
        }
    } else {
        arg.n = 0;
        arg.x = D_8016D8A0.x;
        arg.y = D_8016D8A0.y;
        for (i = 0; i < D_8016D8A0.rows; i++) {
            D_8016D8E9[i] = D_8016D8A0.draw(i, D_8016D8D8 + i, D_8016D8A0.arg);
            func_801409D4_ovl5(2, i, 4, (s32)arg.x, (s32)arg.y, 1);
            func_801409D4_ovl5(2, i, 0x23, 0, D_8016D8E9[i], 1);
            func_801409D4_ovl5(2, i, 0, 0x8005, 0, 1);
            arg.y += D_8016D8A0.rowHeight;
        }
        for (; i < 6; i++) {
            func_801409D4_ovl5(2, i, 0, 0x80, 0, 1);
        }
        cur = D_8016D8D4 - D_8016D8D8;
        func_801409D4_ovl5(2, cur, 0x23, 1, D_8016D8E9[cur], 1);
        D_8016D8E0 = 0;
    }
}
