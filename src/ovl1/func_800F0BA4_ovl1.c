#include "common.h"

typedef struct {
    u8 *unk0;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk800F0BA4;

s32 func_800F0B84_ovl1(u8);

/* func_800F0BA4_ovl1 - name: measureFontText(slot)
 *
 * Measures the text of slot in overlay 1's font: width (+0x10, the widest), height 25 (+0xE), pitch rounded up to 16
 * (+0xC) and the size of its image at 4 bits a pixel (+8).
 */
void func_800F0BA4_ovl1(Unk800F0BA4 *arg0) {
    s32 w;
    u8 *s;
    s32 max;
    s32 pad[2];
    s16 t;

    s = arg0->unk0;
    max = 0;
    w = 0;
    while (*s != 0) {
        w += func_800F0B84_ovl1(*s++);
        if (max < w) {
            max = w;
        }
    }
    arg0->unkE = 0x19;
    t = (max + 0x12) & ~0xF;
    arg0->unk10 = max + 1;
    arg0->unk8 = ((arg0->unkC = t) * arg0->unkE) >> 1;
}
