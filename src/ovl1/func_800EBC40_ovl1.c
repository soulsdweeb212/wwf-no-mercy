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
