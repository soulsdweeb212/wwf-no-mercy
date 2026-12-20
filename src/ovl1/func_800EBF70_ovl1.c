#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk800F8BD4;

#ifdef TARGET_PC
/* PC: D_80097EEC and D_80097EEE are the first two of the four wrestler ids at +0x2C of the run record D_80097EC0
 * (port_decls.h, RunRecord), the only variable there. */
extern RunRecord D_80097EC0;
#define D_80097EEC D_80097EC0.unk2C[0]
#define D_80097EEE D_80097EC0.unk2C[1]
#else
extern u16 D_80097EEC;
extern u16 D_80097EEE;
#endif
extern Unk800F8BD4 D_800F8BD4[];

/* func_800EBF70_ovl1 - name: pickFreeOpponent(row)
 *
 * Returns the first of the three codes of row `row` of D_800F8BD4 whose id (low 12 bits) is neither of the run's two
 * wrestlers (run record +0x2C and +0x2E); the third code when the first two both are.
 */
u16 func_800EBF70_ovl1(s32 arg0) {
    Unk800F8BD4 *p = &D_800F8BD4[arg0];
    u16 v0 = p->unk0;
    u16 a = D_80097EEC;
    u16 b = D_80097EEE;
    u16 v1;

    if ((v0 & 0xFFF) != a && (v0 & 0xFFF) != b) {
        return v0;
    }
    v1 = p->unk2;
    if ((v1 & 0xFFF) != a && (v1 & 0xFFF) != b) {
        return v1;
    }
    return p->unk4;
}
