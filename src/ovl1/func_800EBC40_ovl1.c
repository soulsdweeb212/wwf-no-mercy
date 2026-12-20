#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
} S54;

typedef struct {
    u16 unk0[12];
    u8 unk18[2][8];
} S2C;

typedef struct {
    u8 pad0[0x2C];
    S2C unk2C;
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    S54 *unk54;
#endif
    u8 pad58[0xA0];
    u8 unkF8[4][8];
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow) &&
                   offsetof(S80097EC0, unkF8) == offsetof(RunRecord, unkF8),
               "S80097EC0 follows RunRecord");
#endif

void bcopy(void *, void *, s32);
void func_80109238_ovl3(u8 *);
extern S80097EC0 D_80097EC0;
#ifdef TARGET_PC
/* PC: D_80097EEC is the field +0x2C of the run record D_80097EC0, the only variable there (docs/port.md, "Names inside
 * other objects"). */
#define D_80097EEC D_80097EC0.unk2C
#else
extern S2C D_80097EEC;
#endif
extern s32 D_800A4038[];
extern u8 D_800F8BC4[];
extern u8 D_800F8BCC[];

/* func_800EBC40_ovl1 - name: copyWrestlerState(slot, code, keep, saved)
 *
 * For slot (or all four slots when slot < 0) whose wrestler D_800A4038[slot] is above 0:
 *   - with keep: when the wrestler is one of the run's first two (run record +0x2C, +0x2E), copies the slot's row at
 *     run record +0xF8 into that wrestler's own copy at +0x44 (or +0x4C), after setting the row to its full values
 *     (func_80109238_ovl3: 0xFF, five 50s and two 0s) unless bit 0 of the current match's +0x10 is set;
 *   - without keep: fills the slot's +0xF8 row from code's nibbles when code has bits in 0xFF00 (byte 0 from
 *     D_800F8BC4[bits 8 to 11], bytes 1 to 5 from D_800F8BCC[bits 12 to 15], byte 6 0), else from the copy number
 *     `saved` at +0x44 when saved is 0 or more, else with the full values (func_80109238_ovl3).
 *
 * Terms:
 *   +0xF8 row   eight bytes per slot in the run record: health and five body values (inferred: overlay 4's
 *               func_80114514 writes them at a match's end, and setEntrant gives 100 and five 50s).
 *
 * Worth knowing:
 *   - From code, byte 7 of the row gets whatever the stack held: the code sets bytes 0 to 6 only.
 */
void func_800EBC40_ovl1(s32 arg0, u32 arg1, s32 arg2, s32 arg3) {
    u8 buf[8];
    u8 *p;
    s32 i;
    s32 end;

    if (arg0 < 0) {
        i = 0;
        end = 4;
    } else {
        i = arg0;
        end = i + 1;
    }
    for (; i < end; i++) {
        if (D_800A4038[i] > 0) {
            p = NULL;
            if (arg2 != 0) {
                if (D_800A4038[i] == D_80097EEC.unk0[0]) {
                    p = D_80097EEC.unk18[0];
                } else if (D_800A4038[i] == D_80097EEC.unk0[1]) {
                    p = D_80097EEC.unk18[1];
                }
                if (p != NULL) {
#ifdef TARGET_PC
                    /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address */
                    if (!(D_800F8FA4[D_80097EC0.matchRow].unk10 & 1)) {
#else
                    if (!(D_80097EC0.unk54->unk10 & 1)) {
#endif
                        func_80109238_ovl3(D_80097EC0.unkF8[i]);
                    }
                    bcopy(D_80097EC0.unkF8[i], p, 8);
                }
            } else {
                p = buf;
                if (arg1 & 0xFF00) {
                    buf[0] = D_800F8BC4[(arg1 >> 8) & 0xF];
                    buf[1] = buf[2] = buf[3] = buf[4] = buf[5] = D_800F8BCC[(arg1 >> 12) & 0xF];
                    buf[6] = 0;
                } else if (arg3 >= 0) {
                    p = D_80097EEC.unk18[arg3];
                } else {
                    func_80109238_ovl3(p);
                }
                if (p != NULL) {
                    bcopy(p, D_80097EC0.unkF8[i], 8);
                }
            }
        }
    }
}
