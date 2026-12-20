#include "common.h"

typedef struct {
    u8 pad0[0xB];
    u8 unkB;
} Unk54;

typedef struct {
    u8 pad0[0x2C];
    u16 unk2C[20];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    Unk54 *unk54;
#endif
} Unk80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(Unk80097EC0, matchRow) == offsetof(RunRecord, matchRow), "Unk80097EC0 follows RunRecord");
#endif

void func_800EC354_ovl1(s32, s32, s32, s32, s32);
extern Unk80097EC0 D_80097EC0;
#ifdef TARGET_PC
/* PC: the counts of D_800F8CB0's two lists, and two bytes before the lists that D_800F8D84 names
 * (tools/port_tables.py); with its size the variable ends where those lists start. */
extern u16 *D_800F8CB0[];
extern u8 D_800F8CB8[4];
#else
extern u16 *D_800F8CB0[];
extern u8 D_800F8CB8[];
#endif

/* func_800EE3EC_ovl1 - name: placeGroupEntrants(group)
 *
 * Places the entrants of list `group` (D_800F8CB0[group], D_800F8CB8[group] codes) with placeEntrant
 * (func_800EC354_ovl1): slot 0 gets code 0x8000 (the run's first wrestler), player 1 and the current match's +0xB as
 * its setting; each other slot i the computer and setting code >> 14, with code 0x201 when its id is the run's first
 * wrestler, 0x204 when it is the run's third code and a code 0x8002 came before, else its code & 0x3FFF. Returns the
 * count.
 */
s32 func_800EE3EC_ovl1(s32 arg0) {
    u16 *p;
    s32 n;
    s32 flag;
    s32 i;
    s32 c;
    s32 v;

    flag = 0;
    p = D_800F8CB0[arg0];
    n = D_800F8CB8[arg0];
#ifdef TARGET_PC
    /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address (port_decls.h, RunRecord). */
    func_800EC354_ovl1(0, 0x8000, 1, D_800F8FA4[D_80097EC0.matchRow].unkB, 0);
#else
    func_800EC354_ovl1(0, 0x8000, 1, D_80097EC0.unk54->unkB, 0);
#endif
    for (i = 1; i < n; i++) {
        c = p[i] & 0xFFF;
        if (c == D_80097EC0.unk2C[0]) {
            v = 0x201;
        } else if (flag != 0 && c == D_80097EC0.unk2C[2]) {
            v = 0x204;
        } else {
            if (p[i] == 0x8002) {
                v = 0x8002;
                flag = -1;
            } else {
                v = p[i] & 0x3FFF;
            }
        }
        func_800EC354_ovl1(i, v, 0, p[i] >> 14, 0);
    }
    return n;
}
