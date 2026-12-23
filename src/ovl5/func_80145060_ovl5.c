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

extern u8 D_8016D8E8;

void func_800030F4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80139B90_ovl5 and func_801390A8_ovl5 (group C) */
s32 func_80139B90_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
#endif
void func_80146844_ovl5(void);

/* Opens a list: copies its description, makes the row objects and the scroll bar. */
void func_80145060_ovl5(List *list) {
    Arg arg;
    s32 i, half;
    f32 h;

    if (list->rows <= 0 || list->count <= 0) {
        return;
    }
    func_800030F4();
    for (i = 0; i < 6; i++) {
        D_8016D8E9[i] = 0;
    }
    D_8016D8A0 = *list;
    if (D_8016D8A0.rows > 5) {
        D_8016D8A0.rows = 5;
    }
    if (D_8016D8A0.rows > D_8016D8A0.count) {
        D_8016D8A0.rows = D_8016D8A0.count;
    }
    D_8016D8D4 = D_8016D8A0.first;
    if (D_8016D8D4 < 0 || D_8016D8D4 > D_8016D8A0.count - 1) {
        D_8016D8D4 = 0;
    }
    D_8016D8DC = D_8016D8A0.count - 1;
    D_8016D8D8 = D_8016D8A0.count - D_8016D8A0.rows;
    while (D_8016D8D4 < D_8016D8D8 || D_8016D8D4 > D_8016D8DC) {
        D_8016D8D8--;
        D_8016D8DC--;
    }
    if (D_8016D8D8 > 0 && D_8016D8D4 == D_8016D8D8) {
        D_8016D8D8--;
        D_8016D8DC--;
    }
    arg.n = 10;
    arg.x = 0.0f;
    arg.y = 0.0f;
    for (i = 0; i < D_8016D8A0.rows; i++) {
        D_8016D8E9[i] = D_8016D8A0.draw(i, D_8016D8D8 + i, D_8016D8A0.arg);
        func_801409D4_ovl5(2, i, 4, D_8016D8A0.x, D_8016D8A0.y, 1);
        func_801409D4_ovl5(2, i, 0x10, arg.n, 0, 1);
#ifdef TARGET_PC
        /* PC: the move's address passes whole (func_801409D4_ovl5 takes pointer-wide values). */
        func_801409D4_ovl5(2, i, 0xC, (intptr_t)&arg, 0, 1);
#else
        func_801409D4_ovl5(2, i, 0xC, &arg, 0, 1);
#endif
        arg.y += D_8016D8A0.rowHeight;
    }
    for (; i < 6; i++) {
        func_801409D4_ovl5(2, i, 0, 0x80, 0, 1);
    }
    for (i = 0; i < 5; i++) {
        if (i == D_8016D8D4 - D_8016D8D8) {
            func_801409D4_ovl5(2, i, 0x23, 1, D_8016D8E9[i], 1);
        } else {
            func_801409D4_ovl5(2, i, 0x23, 0, D_8016D8E9[i], 1);
        }
    }
    D_8016D8E0 = 0;
    D_8016D8E8 = D_8016D8A0.rows < D_8016D8A0.count;
    if (D_8016D8E8 != 0) {
        if (D_8016D8A0.barY == 0) {
            D_8016D8A0.barY = (s32)((D_8016D8A0.rows - 1) * (D_8016D8A0.rowHeight * 0.5f)) + D_8016D8A0.y;
        }
        if (D_8016D8A0.barHeight == 0) {
            D_8016D8A0.barHeight = D_8016D8A0.rowHeight * (D_8016D8A0.rows - 1);
        }
        func_80139B90_ovl5(2, 0x13, D_8016D8A0.barX, D_8016D8A0.barY, D_8016D8A0.barWidth, D_8016D8A0.barHeight, 0x49E0, 0x49DF,
                           0x20, 0, 0x30, 0x10, -1, -1, 0);
        func_801409D4_ovl5(2, 0x13, 0x10, 10, 0, 0);
        func_801409D4_ovl5(2, 0x13, 0xA, 0, 0, 0);
        h = (f32)D_8016D8A0.barHeight * D_8016D8A0.rows / D_8016D8A0.count;
        if (h < 2.0f) {
            h = 2.0f;
        }
        func_80139B90_ovl5(2, 0x12, 0, 0, (s32)(D_8016D8A0.barWidth * 0.9f), (s32)h, 0x49E0, 0x49DF,
                           0x10, 0, 0x20, 0x10, -1, -1, 0);
        func_801409D4_ovl5(2, 0x12, 0x10, 10, 0, 0);
        func_801409D4_ovl5(2, 0x12, 0xA, -100, 0, 0);
        half = (D_8016D8A0.barHeight + D_8016D8A0.barWidth) >> 1;
        func_801390A8_ovl5(2, 0x14, D_8016D8A0.barX, D_8016D8A0.barY - half - 1, D_8016D8A0.barWidth, D_8016D8A0.barWidth,
                           0x49B3, 0x49B2, -1, -1, 0x1000);
        func_801390A8_ovl5(2, 0x15, D_8016D8A0.barX, D_8016D8A0.barY + half, D_8016D8A0.barWidth, D_8016D8A0.barWidth,
                           0x49B3, 0x49B2, -1, -1, 0x1000);
        func_801409D4_ovl5(2, 0x14, 5, 180, 0, 0);
        func_801409D4_ovl5(2, 0x14, 0x28, 0, 0, 0);
        func_801409D4_ovl5(2, 0x15, 0x28, 0, 0, 0);
        func_80146844_ovl5();
    } else {
        func_801409D4_ovl5(2, 0x13, 0x12, 10, 0, 0);
        func_801409D4_ovl5(2, 0x12, 0x12, 10, 0, 0);
        func_801409D4_ovl5(2, 0x14, 0x12, 10, 0, 0);
        func_801409D4_ovl5(2, 0x15, 0x12, 10, 0, 0);
    }
    D_8016D8E4 = 12;
}
