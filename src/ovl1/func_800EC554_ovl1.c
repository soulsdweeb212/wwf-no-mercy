#include "common.h"

typedef struct {
    u8 pad0[0xB];
    u8 unkB;
} S54;

typedef struct {
    u8 pad0[0x11];
    u8 unk11;
    u8 pad12[0x1A];
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u16 unk32;
    u8 pad34[0x20];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    S54 *unk54;
#endif
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow), "S80097EC0 follows RunRecord");
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

#ifdef TARGET_PC
/* PC: port_decls.h declares D_800FBE68 with this row type. */
typedef EntrantChoice E800FBE68;
#else
typedef struct {
    u16 unk0[4];
    u16 unk8;
    u16 unkA;
} E800FBE68;
#endif

#ifdef TARGET_PC
/* PC: the definition's parameters, five s32; the N64 caller passes the fourth as a u8. */
s32 func_800EC354_ovl1(s32, s32, s32, s32, s32);
#else
s32 func_800EC354_ovl1(s32, s32, s32, u8, s32);
#endif
extern S80097EC0 D_80097EC0;
extern S800A9478 D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800FBE68 */
extern E800FBE68 D_800FBE68[];
#endif

/* func_800EC554_ovl1 - name: pickEntrant(match, slot)
 *
 * Fills entrant slot slot for match match of D_800FBE68 (four candidate codes and a value at +0xA): a special code
 * (0x8000, 0x8001) passes the flag; else the first candidate that is not one of the run's wrestlers (D_80097EC0 +0x2C,
 * +0x30, and +0x2E, +0x32 for kind 1). Stores it with func_800EC354_ovl1.
 */
void func_800EC554_ovl1(s32 arg0, s32 arg1) {
    s32 arr[4];
    E800FBE68 *p = &D_800FBE68[arg0];
    s32 i;
    s32 j;
    s32 flag;
    u16 x;

    arr[1] = arr[2] = arr[3] = 0xFFF;
    arr[0] = D_80097EC0.unk2C;
    if (D_80097EC0.unk11 == 1) {
        arr[2] = D_80097EC0.unk2E;
        arr[3] = D_80097EC0.unk32;
    }
    if (D_80097EC0.unk11 < 7) {
        arr[1] = D_80097EC0.unk30;
    }
    flag = 0;
    x = p->unk0[0];
    if (x & 0x8000) {
        i = 0;
        if (x == 0x8000 || (x == 0x8001 && (((D_800A9478.unk104 & 0xA) != 0) & (arg1 == 1)))) {
            flag = 1;
        }
    } else {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if ((p->unk0[i] & 0xFFF) == arr[j]) {
                    break;
                }
            }
            if (j == 4) {
                break;
            }
        }
    }
#ifdef TARGET_PC
    /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address (port_decls.h, RunRecord). */
    func_800EC354_ovl1(arg1, p->unk0[i], flag, D_800F8FA4[D_80097EC0.matchRow].unkB, p->unkA);
#else
    func_800EC354_ovl1(arg1, p->unk0[i], flag, D_80097EC0.unk54->unkB, p->unkA);
#endif
}
