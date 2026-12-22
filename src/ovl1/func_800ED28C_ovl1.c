#include "common.h"

typedef struct {
    u8 a[0x64];
    u8 b[10];
} S58;

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u16 unk14;
    u16 unk16;
    s32 unk18;
    u8 pad1C[0x10];
    u16 unk2C[8];
    u8 unk3C[8];
    u8 unk44[2][8];
    s32 unk54;
    S58 unk58;
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord; S58 covers its rows of matches
 * (RunMatchLog, 0x64 bytes) and the 10 bytes at +0xBC. unk54 is RunRecord's matchRow, which this file does not use. */
_Static_assert(offsetof(S80097EC0, unk10) == offsetof(RunRecord, unk10) &&
                   offsetof(S80097EC0, unk14) == offsetof(RunRecord, unk14) &&
                   offsetof(S80097EC0, unk18) == offsetof(RunRecord, unk18) &&
                   offsetof(S80097EC0, unk2C) == offsetof(RunRecord, unk2C) &&
                   offsetof(S80097EC0, unk3C) == offsetof(RunRecord, unk3C) &&
                   offsetof(S80097EC0, unk44) == offsetof(RunRecord, unk44) &&
                   offsetof(S80097EC0, unk54) == offsetof(RunRecord, matchRow) &&
                   offsetof(S80097EC0, unk58) == offsetof(RunRecord, unk58) &&
                   offsetof(S80097EC0, unk58.b) == offsetof(RunRecord, unkBC),
               "S80097EC0 follows RunRecord");
#endif

typedef struct {
    u8 pad0[0x101];
    u8 unk101;
    u8 pad102[0x26];
    u16 unk128;
    u8 unk12A;
    u8 pad12B[9];
    u16 unk134;
    u8 unk136;
} S800A9478;

void bzero(void *, s32);
void func_8000A470(s32);
void func_800EBB68_ovl1(s32);
u16 func_800EBEF8_ovl1(s32, s32);
u16 func_800EBF70_ovl1(s32);
void func_800EC9EC_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800ED130_ovl1 */
void func_800ED130_ovl1(u16);
#endif
s32 func_800ED15C_ovl1(s32);
void func_80109238_ovl3(u8 *);
extern S80097EC0 D_80097EC0;
extern S800A9478 D_800A9478;
extern u16 D_800F8E90[][14];

/* func_800ED28C_ovl1 - name: startRun()
 *
 * Starts a run of row D_800A9478 + 0x101 with the chosen wrestlers: clears the run's fields, puts the chosen wrestler
 * (and the partner for kinds 1 and 6) in slots 0 and 1 and their opponents' defaults in 2 and 3 (from rowPickCode or
 * func_800EBF70_ovl1), picks the first match (func_800ED130_ovl1), clears the results, and returns 0x17.
 */
s32 func_800ED28C_ovl1(void) {
    s32 r;
    s32 s;
    s32 i;

    func_8000A470(6);
    if (D_80097EC0.unk16 == 0xB) {
        func_800EBB68_ovl1(0xB);
        return 0x17;
    }
    D_80097EC0.unk10 = 1;
    D_80097EC0.unk18 = 0;
    D_80097EC0.unk13 = 0;
    D_80097EC0.unk11 = D_800A9478.unk101;
    for (i = 0; i < 8; i++) {
        D_80097EC0.unk3C[i] = 0;
        D_80097EC0.unk2C[i] = 0;
    }
    D_80097EC0.unk2C[0] = D_800A9478.unk128;
    D_80097EC0.unk3C[0] = D_800A9478.unk12A;
    if (D_80097EC0.unk11 == 1) {
        D_80097EC0.unk2C[1] = D_800A9478.unk134;
        D_80097EC0.unk3C[1] = D_800A9478.unk136;
    } else if (D_80097EC0.unk11 == 6) {
        r = func_800EBEF8_ovl1((D_800A9478.unk128 & 0xFFF) | (D_800A9478.unk12A << 12), 0);
        D_80097EC0.unk2C[1] = r & 0xFFF;
        D_80097EC0.unk3C[1] = (r >> 12) & 3;
    }
    func_80109238_ovl3(D_80097EC0.unk44[0]);
    func_80109238_ovl3(D_80097EC0.unk44[1]);
    if (D_80097EC0.unk11 < 7) {
        r = func_800ED15C_ovl1(D_80097EC0.unk11);
        if (D_80097EC0.unk11 == 1) {
            if ((r & 0xFFF) != D_80097EC0.unk2C[0]) {
                if ((r & 0xFFF) == D_80097EC0.unk2C[1]) {
                    r = (D_80097EC0.unk2C[0] & 0xFFF) | (D_80097EC0.unk3C[0] << 12);
                } else {
                    r = func_800ED15C_ovl1(7);
                    if ((r & 0xFFF) == D_80097EC0.unk2C[1]) {
                        r = (D_80097EC0.unk2C[0] & 0xFFF) | (D_80097EC0.unk3C[0] << 12);
                    }
                }
            }
        }
        if ((r & 0xFFF) == D_80097EC0.unk2C[0]) {
            D_80097EC0.unk2C[2] = D_80097EC0.unk2C[0];
            D_80097EC0.unk3C[2] = D_80097EC0.unk3C[0];
            D_80097EC0.unk2C[3] = D_80097EC0.unk2C[1];
            D_80097EC0.unk3C[3] = D_80097EC0.unk3C[1];
            func_800ED130_ovl1(D_800F8E90[D_80097EC0.unk11][1]);
        } else {
            s = 0;
            r = func_800ED15C_ovl1(D_80097EC0.unk11);
            if (r != 0) {
                if (D_80097EC0.unk11 == 1) {
                    s = func_800ED15C_ovl1(7);
                } else if (D_80097EC0.unk11 == 6) {
                    s = func_800EBEF8_ovl1(r, 0);
                }
            } else {
                r = func_800EBF70_ovl1(D_80097EC0.unk11);
                if (D_80097EC0.unk11 == 1) {
                    s = func_800EBF70_ovl1(7);
                } else if (D_80097EC0.unk11 == 6) {
                    s = func_800EBEF8_ovl1(r, 0);
                }
            }
            D_80097EC0.unk2C[2] = r & 0xFFF;
            D_80097EC0.unk3C[2] = (r >> 12) & 3;
            if (s != 0) {
                D_80097EC0.unk2C[3] = s & 0xFFF;
                D_80097EC0.unk3C[3] = (s >> 12) & 3;
            }
            func_800ED130_ovl1(D_800F8E90[D_80097EC0.unk11][0]);
        }
    } else {
        func_800ED130_ovl1(D_800F8E90[D_80097EC0.unk11][0]);
    }
    func_800EBB68_ovl1(2);
    bzero(&D_80097EC0.unk58, 0x64);
    for (i = 0; i < 10; i++) {
        D_80097EC0.unk58.b[i] = 0xFF;
    }
    func_800EC9EC_ovl1();
    return 0x17;
}
