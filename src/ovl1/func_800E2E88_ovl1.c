#include "common.h"

#ifdef TARGET_PC
/* PC: the options at +0x12 to +0x14 lie in D_800A946E, which the main program's files name as a variable of its own,
 * so on the PC this view of D_800A945C ends before it and the code reaches them through D_800A946E (docs/port.md,
 * "Names inside other objects"). */
typedef struct S800A945C {
    char pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
} S800A945C;
extern u8 D_800A946E[3];
#else
typedef struct S800A945C {
    char pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
} S800A945C;
#endif
typedef struct S800A875C {
    char pad0[4];
    u8 unk4[4][9];
} S800A875C;

extern S800A875C D_800A875C;
extern S800A945C D_800A945C;
extern u8 *D_800F6134;

/* func_800E2E88_ovl1 - name: loadOptions()
 *
 * The other way of saveOptions (func_800E2CAC_ovl1): unpacks the options and the four sets of rules from +0x6B58 of
 * the save image into D_800A945C + 0xC to + 0x14 and D_800A875C + 4.
 */
void func_800E2E88_ovl1(void) {
    s32 i;
    u32 options;
    u32 rules;
    u8 *p;

    options = D_800F6134[0x6B58] | (D_800F6134[0x6B59] << 8) | (D_800F6134[0x6B5A] << 16);
    D_800A945C.unkC = options & 7;
    D_800A945C.unkD = (options >> 3) & 1;
    D_800A945C.unkE = (options >> 4) & 1;
    D_800A945C.unkF = (options >> 5) & 1;
    D_800A945C.unk10 = (options >> 6) & 1;
    D_800A945C.unk11 = (options >> 7) & 7;
#ifdef TARGET_PC
    /* PC: the options at +0x12 to +0x14 are D_800A946E's three bytes (see above). */
    D_800A946E[0] = (options >> 10) & 3;
    D_800A946E[1] = (options >> 12) & 0xF;
    D_800A946E[2] = (options >> 16) & 3;
#else
    D_800A945C.unk12 = (options >> 10) & 3;
    D_800A945C.unk13 = (options >> 12) & 0xF;
    D_800A945C.unk14 = (options >> 16) & 3;
#endif
    for (i = 0; i < 4; i++) {
        p = D_800F6134 + (i * 3 + 0x6B5B);
        rules = p[0] | (p[1] << 8) | (p[2] << 16);
        D_800A875C.unk4[i][0] = rules & 7;
        D_800A875C.unk4[i][1] = (rules >> 3) & 7;
        D_800A875C.unk4[i][2] = (rules >> 6) & 7;
        D_800A875C.unk4[i][3] = (rules >> 9) & 7;
        D_800A875C.unk4[i][4] = (rules >> 12) & 7;
        D_800A875C.unk4[i][5] = (rules >> 15) & 7;
        D_800A875C.unk4[i][6] = (rules >> 18) & 7;
        D_800A875C.unk4[i][7] = rules >> 21;
    }
}
