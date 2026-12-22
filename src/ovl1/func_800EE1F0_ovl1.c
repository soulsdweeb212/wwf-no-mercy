#include "common.h"

typedef struct {
    u8 pad0[8];
    u16 unk8;
} S54;

typedef struct {
    s16 unk0[4];
    u8 unk8;
    u8 unk9;
} E58;

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 pad11[0x43];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    S54 *unk54;
#endif
    E58 unk58[10];
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord, and E58 those of its rows,
 * RunMatchLog (unk8 the match's kind, unk9 its result). */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow) &&
                   offsetof(S80097EC0, unk58) == offsetof(RunRecord, unk58),
               "S80097EC0 follows RunRecord");
_Static_assert(sizeof(E58) == sizeof(RunMatchLog) && offsetof(E58, unk8) == offsetof(RunMatchLog, kind) &&
                   offsetof(E58, unk9) == offsetof(RunMatchLog, result),
               "E58 follows RunMatchLog");
#endif

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

typedef struct {
    u8 unk0;
    u8 pad1[7];
} E800FA720;

s32 func_800EDD84_ovl1(u32);
s32 func_800EDE48_ovl1(u32);
void func_800EE084_ovl1(E58 *);
s32 func_800ED958_ovl1(u32, s32);
s32 func_80138360_ovl3(void);
extern S80097EC0 D_80097EC0;
extern S800A9478 D_800A9478;
extern u32 D_800F8DC4[];
extern E800FA720 D_800FA720[];

/* func_800EE1F0_ovl1 - name: findNextRunMatch()
 *
 * After a run's match: records the result in row (run record +0x10) - 1 of the run's results (run record +0x58, 10
 * bytes a row): with rule flag 0x200 the order of the entrants (func_800EE084_ovl1), else byte 9 gets the result of
 * func_80138360_ovl3. Then walks the current match's list of links in D_800FA720 (from its row of D_800F8FA4, +8)
 * and returns the first entry all of whose conditions hold, or the end entry (key 0). An entry's conditions are the
 * groups of bits of D_800F8DC4[key] that are set: 0x7, 0x3000 and 0x70000 and each bit from 0x100000 up
 * (checkMatchCondition, func_800ED958_ovl1, with the result), 0x70 (func_800EDD84_ovl1) and 0xF00
 * (func_800EDE48_ovl1); each returns -1 when it holds.
 *
 * Worth knowing:
 *   - An entry with no condition bits is never chosen.
 *   - func_80138360_ovl3 is reached only while overlay 3 is loaded.
 */
E800FA720 *func_800EE1F0_ovl1(void) {
#ifdef TARGET_PC
    /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address (port_decls.h, RunRecord). */
    E800FA720 *e = &D_800FA720[D_800F8FA4[D_80097EC0.matchRow].unk8];
#else
    E800FA720 *e = &D_800FA720[D_80097EC0.unk54->unk8];
#endif
    E58 *p = &D_80097EC0.unk58[D_80097EC0.unk10 - 1];
    s32 r = func_80138360_ovl3();
    u32 flags;
    u32 mask;
    s32 res;
    s32 i;

    if (D_800A9478.unk104 & 0x200) {
        func_800EE084_ovl1(p);
    } else {
        p->unk9 = r;
    }
    for (; e->unk0 != 0; e++) {
        res = 0;
        flags = D_800F8DC4[e->unk0];
        for (i = 0; i < 0x20; i++) {
            if (i >= 0x14) {
                mask = 1 << i;
            } else {
                switch (i) {
                case 0:
                    mask = 7;
                    break;
                case 1:
                    mask = 0x3000;
                    break;
                case 2:
                    mask = 0x70;
                    break;
                case 3:
                    mask = 0xF00;
                    break;
                case 4:
                    mask = 0x70000;
                    break;
                default:
                    mask = 0;
                    break;
                }
            }
            if (flags & mask) {
                switch (i) {
                case 2:
                    res = func_800EDD84_ovl1(flags & 0x70);
                    break;
                case 3:
                    res = func_800EDE48_ovl1(flags & 0xF00);
                    break;
                default:
                    res = func_800ED958_ovl1(flags & mask, r);
                    break;
                }
                if (res == 1) {
                    res = 0;
                    break;
                }
            }
        }
        if (res < 0) {
            break;
        }
    }
    return e;
}
