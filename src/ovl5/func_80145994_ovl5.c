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
extern s32 D_8016D8E4;
extern u8 D_8016D8E9[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif

/* One entry down: scrolls the row objects up when the cursor gets to the last row. */
void func_80145994_ovl5(void) {
    Arg arg;
    s32 row, n, last, i;
    u8 k;

    if (D_8016D8D4 < D_8016D8A0.count - 1) {
        row = D_8016D8D4 - D_8016D8D8;
        n = D_8016D8A0.rows - D_8016D8E0;
        if (row < n + 1) {
            row += D_8016D8E0;
        } else {
            row -= n + 1;
        }
        func_801409D4_ovl5(2, row, 0x23, 0, D_8016D8E9[row], 1);
        D_8016D8E4 = 4;
        D_8016D8D4++;
        k = 0;
        while (D_8016D8DC - 1 < D_8016D8D4) {
            if (D_8016D8DC >= D_8016D8A0.count - 1) {
                break;
            }
            D_8016D8DC++;
            D_8016D8D8++;
            k++;
            last = D_8016D8E0 - 1;
            if (last < 0) {
                last = D_8016D8A0.rows;
            }
            D_8016D8E9[last] = D_8016D8A0.draw(last, D_8016D8DC, D_8016D8A0.arg);
            func_801409D4_ovl5(2, D_8016D8E0, 0xF, 2, 0, 1);
            arg.x = D_8016D8A0.x;
            arg.y = D_8016D8A0.y + D_8016D8A0.rowHeight * (D_8016D8A0.rows + k - 1);
            func_801409D4_ovl5(2, last, 4, (s32)arg.x, (s32)arg.y, 1);
            func_801409D4_ovl5(2, last, 0x10, 2, 0, 1);
            arg.n = 4;
            arg.x = 0.0f;
            arg.y = (f32)-D_8016D8A0.rowHeight * k;
            for (i = D_8016D8E0; i <= D_8016D8A0.rows; i++) {
                func_801409D4_ovl5(2, i, 0x23, 0, D_8016D8E9[i], 1);
                func_801409D4_ovl5(2, i, 0xA, -1000, 0, 2);
#ifdef TARGET_PC
                /* PC: the move's address passes whole (func_801409D4_ovl5 takes pointer-wide values). */
                func_801409D4_ovl5(2, i, 0xC, (intptr_t)&arg, 0, 1);
#else
                func_801409D4_ovl5(2, i, 0xC, &arg, 0, 1);
#endif
            }
            if (last < D_8016D8E0) {
                for (i = 0; i <= last; i++) {
                    func_801409D4_ovl5(2, i, 0x23, 0, D_8016D8E9[i], 1);
                    func_801409D4_ovl5(2, i, 0xA, -1000, 0, 2);
#ifdef TARGET_PC
                    /* PC: the move's address passes whole (func_801409D4_ovl5 takes pointer-wide values). */
                    func_801409D4_ovl5(2, i, 0xC, (intptr_t)&arg, 0, 1);
#else
                    func_801409D4_ovl5(2, i, 0xC, &arg, 0, 1);
#endif
                }
            }
            D_8016D8E0++;
            if (D_8016D8E0 > D_8016D8A0.rows) {
                D_8016D8E0 = 0;
            }
        }
        row = D_8016D8D4 - D_8016D8D8;
        n = D_8016D8A0.rows - D_8016D8E0;
        if (row < n + 1) {
            row += D_8016D8E0;
        } else {
            row -= n + 1;
        }
        func_801409D4_ovl5(2, row, 0x23, 1, D_8016D8E9[row], 1);
    }
}
