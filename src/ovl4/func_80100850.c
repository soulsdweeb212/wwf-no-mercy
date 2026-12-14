#include "common.h"

typedef struct { u8 pad[0xD4]; s16 arr[8][0x224]; } Big;
extern s32 func_8012E0DC(s32);
extern s32 func_8012E294(s32, s32);
extern s16 D_80145D74[];
extern char *D_80159618;
extern char *D_8015A6F0;
extern char *D_8016B8E8;
#ifdef TARGET_PC
/* PC: D_8008F99C names an address before the object at D_8008FA70, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8008FA70[];
#define D_8008F99C (*(Big *)((uptr)D_8008FA70 - 0xD4))
#else
extern Big D_8008F99C;
#endif
extern s16 D_8015A700[];

s32 func_80100850(void) {
    s32 idx;
    s32 d;
    s32 a1;
    char *tbl;
    if (!(*(u16 *)(D_80159618 + 0x80) & 8)) {
        return 0;
    }
    d = func_8012E0DC(func_8012E294(*(s32 *)(D_8015A6F0 + 0x64), *(s32 *)(D_80159618 + 0x10C)));
    if (*(u16 *)(D_80159618 + 0x8A) & 1) {
        if (d < 0x400) {
            idx = (-((*(u16 *)(D_80159618 + 0x80) & 0x10) != 0) & 7) | 3;
        } else {
            idx = (-((*(u16 *)(D_80159618 + 0x80) & 0x10) != 0) & 5) | 1;
        }
    } else if (d < 0x400) {
        idx = (*(u16 *)(D_80159618 + 0x80) >> 2) & 4;
    } else {
        idx = (-((*(u16 *)(D_80159618 + 0x80) & 0x10) != 0) & 6) | 2;
    }
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle */
    tbl = SLOT_PTR(char, *(u32 *)(D_8015A6F0 + 0x88));
#else
    tbl = *(char **)(D_8015A6F0 + 0x88);
#endif
    a1 = D_80145D74[idx];
    if (!(*(s32 *)(tbl + a1 * 0x24 + 0x20) & 0x200)) {
        return D_8015A700[D_8008F99C.arr[*(s16 *)(D_8016B8E8 + 0x9E)][a1]] + 0x3322 == 0x3E3D;
    } else {
        return 1;
    }
}
