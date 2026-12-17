#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u8 unkC;
} Unk54;

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 pad12[0x3C];
    u16 unk4E[1][5];
} Unk80097EC0;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Unk800A10E4;

void func_800EBE0C_ovl1(s32, s32);
#ifdef TARGET_PC
/* PC: func_800EBFDC_ovl1 returns a u16, as its definition does. It takes a record of its own (four u16, then two
 * bytes), which this file reaches as the u16 that start it. */
u16 func_800EBFDC_ovl1(s32, void *);
#else
s32 func_800EBFDC_ovl1(s32, u16 *);
#endif
extern Unk80097EC0 D_80097EC0;
extern Unk54 *D_80097F14;
extern Unk800A10E4 D_800A10E4;

/* func_800EDFBC_ovl1 - name: pickMatchOpponents()
 *
 * Unless the match forbids it (D_80097F14 +0xC bit 0x10, D_800A10E4 +8 bits 0xA0000), picks the codes in places 4 and
 * 5 of the current match's entry (func_800EBFDC_ovl1) and passes them to func_800EBE0C_ovl1.
 *
 * Worth knowing:
 *   - b is left unset unless the run's kind is 1, as in the N64 code.
 */
void func_800EDFBC_ovl1(void) {
    s32 a;
    s32 b;

    if (!(D_80097F14->unkC & 0x10) && !(D_800A10E4.unk8 & 0xA0000)) {
        a = func_800EBFDC_ovl1(4, D_80097EC0.unk4E[D_80097EC0.unk10]);
        if (D_80097EC0.unk11 == 1) {
            b = func_800EBFDC_ovl1(5, D_80097EC0.unk4E[D_80097EC0.unk10]);
        }
        func_800EBE0C_ovl1(a, b);
    }
}
