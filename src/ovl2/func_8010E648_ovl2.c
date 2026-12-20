#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
} Sub;

typedef struct {
    u8 pad0[0x11];
    u8 unk11;
    u8 pad12[4];
    u16 unk16;
    u8 pad18[0x12];
    u16 unk2A;
    u8 pad2C[4];
    u16 unk30;
    u8 pad32[0x22];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
    u8 pad58[0xA0];
    RunWrestlerState unkF8[4]; /* N64 +0xF8: D_80097FBE is byte 6 of entry 0 */
#else
    Sub *unk54;
#endif
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow) &&
                   offsetof(S80097EC0, unkF8) == offsetof(RunRecord, unkF8),
               "S80097EC0 follows RunRecord");
#endif

void func_8000A470(s32);
void func_8001747C(void);
void func_80017568(s32);
void func_800176E8(s32);
void func_80017C64(s32, s32, s32);
void func_8001E7A4(s32);
void func_8002173C(s32);
void func_800DD668_ovl1(s32, s32, s32);
s32 func_800E1DA8_ovl1(s32, s32);
s32 func_800E87E0_ovl1(s32, s32);
s32 func_800E8A14_ovl1(s32);
void func_800F2860_ovl1(s32);
s32 func_80109F88_ovl2(s32, s32);
void func_8010B778_ovl2(s32);
void func_8010CCC8_ovl2(s32);
void func_8010CE3C_ovl2(void);
void func_8010CE80_ovl2(void);
s32 func_8010CF04_ovl2(s32, s32, s32, s32);
s32 func_8010D29C_ovl2(s32);
void func_8010DC70_ovl2(s32);
void func_8010DD38_ovl2(s32);
void func_8010DE5C_ovl2(void);
s32 func_8010DF98_ovl2(s32);
void func_8010E604_ovl2(void);
extern s32 D_800457A0;
extern s8 D_80091CB5[];
#ifndef TARGET_PC /* on PC, these are entries 1 to 3 of D_80091CB5, four s8 (group A's decision) */
extern s8 D_80091CB6;
extern s8 D_80091CB7;
extern s8 D_80091CB8;
#else
#define D_80091CB6 D_80091CB5[1]
#define D_80091CB7 D_80091CB5[2]
#define D_80091CB8 D_80091CB5[3]
#endif
extern u8 D_80097EB8;
extern S80097EC0 D_80097EC0;
#ifndef TARGET_PC /* on PC, D_80097FBE is byte 6 of the run record's RunWrestlerState entries at +0xF8 (view above) */
extern u8 D_80097FBE[];
#endif
extern s32 D_8009ED18;
extern s32 D_8009ED1C;
extern s32 D_800A10D4;
extern s32 D_800A4038[];
extern s32 D_800A872C;
extern s32 D_800A8958[];
extern s32 D_800A93C4;
extern s32 D_800A9418;
#ifdef TARGET_PC
/* PC: D_800A9578 is the field +0x100 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A9578 D_800A9478.unk100
#else
extern s8 D_800A9578;
#endif
extern s16 D_800A9984;
#ifdef TARGET_PC
/* PC: D_800AA084 is the s32 at +0x34 of overlay 4's D_800AA050, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA084;
#endif
extern u8 D_800BD5A0;
extern u8 D_800BD5A2[];
extern u16 D_800BD900[];
extern s32 D_800F5510;
extern s32 D_80104CFC;
extern s16 D_80106158;
extern s32 D_80106260;
extern s32 D_80106614;
#ifdef TARGET_PC
/* PC: D_8010663E is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_8010663E D_80106638.pressed
#else
extern u16 D_8010663E;
#endif
extern s16 D_80106674;
extern s16 D_801066E0;
extern u16 D_8012599A[];
extern s16 D_80133C40;
extern s16 D_80133C46;
extern s16 D_80133C48;
extern s32 D_80133C68;
extern s32 D_80133C74;
extern s32 D_80133C84;
extern s16 D_80133C88;
extern s16 D_80133C8E[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80133C8E[4]; these are its entries 1 to 3 */
extern s16 D_80133C90;
extern s16 D_80133C92;
extern s16 D_80133C94;
#else
#define D_80133C90 D_80133C8E[1]
#define D_80133C92 D_80133C8E[2]
#define D_80133C94 D_80133C8E[3]
#endif
extern s16 D_80133C96[];
extern u16 D_80133C9E;
extern s16 D_8015C8E0;
extern s16 D_8015C8EC;
extern s16 D_8015CCD4;
extern s16 D_8015CD30;
extern s16 D_8015CD78;

void func_8010E648_ovl2(s32 arg0) {
    s32 i;
    s32 t;

    D_80104CFC = 0;
    if (D_8009ED18 >= 0x7FFF) {
        D_8009ED18 = 0x7FFF;
    }
    func_800DD668_ovl1(D_8009ED18, 0x190, 0x28);
    switch (arg0) {
    case 0x29:
        if (D_800A10D4 == 0) {
            func_8000A470(D_800BD5A0);
            D_8009ED1C = 5;
            D_80133C48 = 0xF;
            D_80106614 = 0x3FF;
            D_800F5510 = 0;
            D_8015C8EC = 0;
            D_801066E0 = 0;
            D_80133C46 = 0;
            D_80133C88 = 0;
            D_8015CD30 = 0xFF;
            D_8015C8E0 = 0xFF;
            D_8015CD78 = 0;
            D_8015CCD4 = 0;
            D_80133C40 = D_80097EC0.unk2A;
            func_8010DC70_ovl2(0);
            func_8010CCC8_ovl2(D_80097EC0.unk11);
            for (i = 0; i < 4; i++) {
                D_80133C8E[i] = D_800BD900[i] & 0xFFF;
                D_80133C96[i] = (D_800BD900[i] >> 12) & 3;
#ifdef TARGET_PC
                /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address (RunRecord). */
                if (D_800F8FA4[D_80097EC0.matchRow].unk10 & 4) {
#else
                if (D_80097EC0.unk54->unk10 & 4) {
#endif
                    D_80133C96[i] |= 0x4000;
                }
                if (D_800BD5A2[i] != 0) {
                    D_80133C96[i] |= func_8010CF04_ovl2(D_80133C8E[i], D_80133C96[i], i, D_800BD5A2[i] - 1);
                }
            }
            D_800A10D4 = 1;
            D_8009ED18 = 0;
        } else {
            func_8010DE5C_ovl2();
            if (D_80097EC0.unk16 == 8) {
                D_800A10D4 = 0;
            } else {
                func_800E87E0_ovl1(0, 0x10);
                if (D_8009ED18 < 0x3D) {
                    func_800F2860_ovl1(4);
                    if (D_8009ED18 == 0x3C) {
                        func_8010CE80_ovl2();
                    }
                } else {
                    func_8010CE3C_ovl2();
                }
                if (D_8009ED18 >= 0x46) {
                    D_800A10D4 = 0;
                }
            }
            if (D_800A10D4 == 0) {
                D_80133C48 = 0;
                D_800A872C = 0x2A;
                D_800A10D4 = 0;
                D_8009ED18 = 0;
                D_80133C40 = func_8010D29C_ovl2(D_80133C40);
                if (D_80133C40 == 0) {
                    D_800A872C = 0x2E;
                }
            }
        }
        break;
    case 0x2A:
        func_8010DE5C_ovl2();
        if (func_8010DF98_ovl2(0) != 0) {
            D_80133C40 = func_8010D29C_ovl2(D_80133C40);
            D_8009ED18 = 0;
            D_800A10D4 = 0;
            if (D_80133C40 == 0) {
                D_800A872C = 0x2E;
            }
        }
        break;
    case 0x2B:
        func_8010DD38_ovl2(0);
        D_800A872C = D_80133C84;
        func_8010B778_ovl2(D_80133C84);
        if (D_800A10D4 & 1) {
            if (D_800A872C >= 0x1A) {
                D_80133C74 = 0xFF;
            }
            D_8009ED1C = 5;
            D_800A872C = 0x2A;
            D_80106260 = 0;
            D_8009ED18 = 0;
            D_800A10D4 = 0;
            D_80133C88 = -1;
            D_80133C40 = func_8010D29C_ovl2(D_80133C40);
            if (D_80133C40 == 0) {
                D_800A872C = 0x2E;
            }
        } else {
            D_800A872C = 0x2B;
        }
        break;
    case 0x2C:
        D_80133C88 = 0;
        switch (D_800A10D4) {
        case 0:
            func_8002173C(0);
            func_8001E7A4(1);
            D_80106158 = 0;
            D_80106674 = D_800AA084 & 0xF;
            func_800E1DA8_ovl1(0x37, 0x89);
            if (D_800A9578 == 8) {
                D_80091CB5[0] = D_80091CB6 = D_80091CB7 = D_80091CB8 = -1;
                if (D_80097EC0.unk30 == 0) {
                    D_800A9984 = 0;
                    D_80097EB8 = 0;
                    D_80091CB5[0] = 0;
                } else {
                    for (i = 0; i < 4; i++) {
                        if (D_800BD5A2[i] != 0) {
                            func_8010CF04_ovl2(D_800A4038[i], D_800A8958[i], i, D_800BD5A2[i] - 1);
                        }
                    }
                }
            }
            D_800A93C4 = 0;
            D_800A10D4++;
            break;
        case 1:
            D_80106158++;
            if (func_800E87E0_ovl1(0, 0x10) == 0) {
                if (func_800E8A14_ovl1(0) != 0) {
                    if (D_8010663E & 0x1000) {
                        D_800A93C4 = 1;
                    }
                    D_800A10D4++;
                } else if (D_8009ED18 >= 0xC8) {
                    D_800A10D4++;
                }
            }
            break;
        case 2:
            if (func_800E87E0_ovl1(0xFF, 0x10) == 0) {
                D_80106674 = -1;
                D_80106158 = 0;
                func_8001E7A4(0);
                D_800A872C = func_80109F88_ovl2((D_800A93C4 != 0) ? 0x1A : 3, 0);
                D_8009ED18 = 0;
                D_800A10D4 = 0;
                D_800A9418 = 0;
                D_800A93C4 = 0;
            } else {
                D_80106158++;
            }
            break;
        }
        break;
    case 0x2D:
        switch (D_800A10D4) {
        case 0:
            func_80017568(0);
            D_8009ED1C = 5;
            D_8015CD30 = 0xFF;
            D_8015C8E0 = 0xFF;
            D_8015C8EC = 1;
            D_8015CD78 = 0;
            D_8015CCD4 = 0;
            D_80133C48 = 0;
            D_800A10D4 = 1;
            D_8009ED18 = 0;
            D_800A9418 = 0;
            if (D_80133C40 == 0x204A) {
                for (i = 0; i < 3; i++) {
                    D_80133C8E[i] = D_8012599A[i * 3];
                    D_80133C96[i] = 3;
                    if (D_80133C8E[i] == D_800A4038[D_800A93C4]) {
#ifdef TARGET_PC
                        /* PC: D_80097FBE[i * 8] is byte 6 of the run record's wrestler entry i (view above). */
                        D_80097EC0.unkF8[i].unk0[6] = D_80133C9E;
                    } else {
                        D_80097EC0.unkF8[i].unk0[6] = 0;
#else
                        D_80097FBE[i * 8] = D_80133C9E;
                    } else {
                        D_80097FBE[i * 8] = 0;
#endif
                    }
                }
                D_80133C94 = 0;
                func_80017C64(0, 0, 0);
            } else {
                D_80133C8E[0] = D_800A4038[D_800A93C4];
                t = D_80133C9E;
                D_80133C96[0] = D_800A8958[D_800A93C4];
                D_80133C90 = D_80133C92 = D_80133C94 = 0;
#ifdef TARGET_PC
                /* PC: byte 6 of the run record's wrestler entry 0, as above. */
                D_80097EC0.unkF8[0].unk0[6] = t;
#else
                D_80097FBE[0] = t;
#endif
            }
            D_80133C40 = func_8010D29C_ovl2(D_80133C40);
            D_80133C68 = 1;
            break;
        case 1:
            func_8010DE5C_ovl2();
            if (func_8010DF98_ovl2(1) != 0) {
                D_80133C40 = func_8010D29C_ovl2(D_80133C40);
                D_8009ED18 = 0;
                if (D_80133C40 == 0) {
                    D_800A10D4 = 2;
                }
            }
            break;
        case 2:
            if (func_800E87E0_ovl1(0xFF, 0x20) == 0) {
                func_800176E8(0);
                func_8001747C();
                D_800457A0 = -8;
            }
            break;
        }
        break;
    case 0x2E:
        func_8010DE5C_ovl2();
        if (func_800E87E0_ovl1(0xFF, 0x10) == 0) {
            func_800176E8(0);
            func_8001747C();
            switch (D_80097EC0.unk16) {
            case 3:
                D_80097EC0.unk16 = 4;
                break;
            case 8:
                D_80097EC0.unk16 = 9;
                break;
            }
            D_800457A0 = -8;
        }
        break;
    }
    func_8010E604_ovl2();
}
