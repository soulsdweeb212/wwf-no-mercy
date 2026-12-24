#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
} Sub;

typedef struct {
    u8 pad0[0x54];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    Sub *unk54;
#endif
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow), "S80097EC0 follows RunRecord");
#endif

s32 func_80118064_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s16);
#endif
void func_8000A470(s32);
void func_8000A4DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
void func_800DD668_ovl1(s32, s32, s32);
void func_800E2CAC_ovl1(void);
void func_800E4F80_ovl1(s32);
void func_800E511C_ovl1(void);
s32 func_800E51C8_ovl1(void);
s32 func_800E543C_ovl1(s32);
s32 func_800E87E0_ovl1(s32, s32);
void func_800E883C_ovl1(s32);
s32 func_800E8A14_ovl1(s32);
s32 func_800E8BBC_ovl1(void);
void func_800E8F74_ovl1(void);
void func_800E91D0_ovl1(s32);
void func_800E947C_ovl1(void);
void func_800E9788_ovl1(void);
void func_800E98A0_ovl1(void);
void func_800E99D0_ovl1(s32);
void func_800E9C50_ovl1(s32);
void func_800E9CA0_ovl1(void);
void func_800E9D48_ovl1(s32);
void func_800EA1F4_ovl1(void);
s32 func_800EA24C_ovl1(void);
s32 func_800EA368_ovl1(void);
void func_800EA46C_ovl1(void);
void func_800EA474_ovl1(void);
void func_800EA5D0_ovl1(s32);
s32 func_800EA5F0_ovl1(void);
void func_800EF258_ovl1(void);
void func_800F2860_ovl1(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (an s8, as its definition returns) */
s32 func_801091F0_ovl3(void);
#endif
void func_801100B4_ovl3(s32);
void func_8012D2EC_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130B38_ovl3 (its PC definition returns the next state) */
s32 func_80130B38_ovl3(s32, void *);
#endif
void func_801392F0_ovl3(void);
s32 func_8013B24C_ovl3(s32, s32, s32, s32, s32);
void func_801409E0_ovl3(s32, s32, s32);
void func_8014419C_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80144FE0_ovl3 (its definition takes an s16) */
s32 func_80144FE0_ovl3(s32);
#endif
void func_801453D4_ovl3(void);
void func_80145FC4_ovl3(void *);
extern s32 D_800457A0;
extern s16 D_800457A4;
extern s16 D_800457A6;
extern S80097EC0 D_80097EC0;
extern s32 D_8009ED18;
extern s32 D_800A10D4;
#ifdef TARGET_PC
/* PC: D_800A10EC and D_800A1114 are the s32s at +8 and +0x30 of D_800A10E4, the only variable there (docs/port.md,
 * "Names inside other objects"; overlay 3 reaches +0x30 as D_800A10E4 + 0x30). */
extern s32 D_800A10E4[];
#define D_800A10EC D_800A10E4[2]
#define D_800A1114 D_800A10E4[0x30 / 4]
#else
extern s32 D_800A10EC;
extern s32 D_800A1114;
#endif
extern s8 D_800A3E31;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A84F8[16]; these are the fields +6 and +7 of its entries */
extern s8 D_800A84FE[];
extern s8 D_800A84FF[];
#endif
extern s32 D_800A872C;
extern s16 D_800A8730;
extern s32 D_800A93C4;
extern s32 D_800A9418;
#ifdef TARGET_PC
/* PC: the names below are places inside larger objects, the only variables there (docs/port.md, "Names inside other
 * objects"): D_800A9460 and D_800A9461 are the bytes at +4 and +5 of D_800A945C; D_800A9578, D_800A958E and
 * D_800A9590 the fields +0x100, +0x116 and +0x118 of the record D_800A9478 (port_decls.h, MatchRules). */
extern s8 D_800A945C[];
#define D_800A9460 D_800A945C[4]
#define D_800A9461 D_800A945C[5]
extern MatchRules D_800A9478;
#define D_800A9578 D_800A9478.unk100
#define D_800A958E D_800A9478.unk116
#define D_800A9590 D_800A9478.unk118
#else
extern s8 D_800A9460;
extern s8 D_800A9461;
extern s8 D_800A9578;
extern s16 D_800A958E;
extern s16 D_800A9590;
#endif
extern u8 D_800BD5A0;
extern s32 D_800F295C;
extern s32 D_80104BF0;
extern s32 D_80104BF4;
extern s32 D_80104BF8;
extern s32 D_80104C00;
extern s32 D_80104C04;
extern u8 D_80104C08[];
extern s32 D_80104CD0;
extern s32 D_801056D0;
extern s32 D_801056E0;
extern s32 D_80105814;
extern s32 D_80106260;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_80106438[4], D_80106450[4] and D_801064B0[4] (one entry for each wrestler); the N64's
 * names of entries 1 to 3 reach them through the arrays (pc_rules 3.8), and entry 0 is written [0] below. */
#define D_8010643C D_80106438[1]
#define D_80106440 D_80106438[2]
#define D_80106444 D_80106438[3]
#define D_80106454 D_80106450[1]
#define D_80106458 D_80106450[2]
#define D_8010645C D_80106450[3]
#define D_801064B4 D_801064B0[1]
#define D_801064B8 D_801064B0[2]
#define D_801064BC D_801064B0[3]
#else
extern s32 D_80106438;
extern s32 D_8010643C;
extern s32 D_80106440;
extern s32 D_80106444;
extern s32 D_80106450;
extern s32 D_80106454;
extern s32 D_80106458;
extern s32 D_8010645C;
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
#endif
extern s32 D_80106610;
#ifdef TARGET_PC
/* PC: D_8010663C, D_8010663E and D_80106640 are fields of overlay 1's controller record D_80106638
 * (port_decls.h's PadRecord; docs/port.md, "Names inside other objects"). */
#define D_8010663C D_80106638.held
#define D_8010663E D_80106638.pressed
#define D_80106640 D_80106638.unk8
#else
extern u16 D_8010663C;
extern u16 D_8010663E;
extern u16 D_80106640;
#endif
extern u16 *D_80106678;
#ifdef TARGET_PC
/* PC: overlay 2 uses 0x801581C0, 0x801581E8, 0x8015832C and 0x801595B2 for memory of its own (inside D_80152750), and
 * 0x8015B9E0 (inside its frame bank D_8015A750); this file means overlay 3's variables, which it reaches only beside
 * overlay 3, the menus: in the states that call overlay 3's functions (pc_rules 3.9; port_decls.h declares them).
 * D_801595B2 is +0xA of overlay 3's menu screen 15 (D_80158360_ovl3, MenuScreen; pc_rules 3.8). */
#define D_801581C0 D_801581C0_ovl3
#define D_801581E8 D_801581E8_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_801595B2 (D_80158360_ovl3[15].unkA)
#define D_8015B9E0 D_8015B9E0_ovl3
#else
extern s16 D_801581C0;
extern s8 D_801581E8;
extern s16 D_8015832C;
extern u16 D_801595B2;
extern s32 D_8015B9E0;
#endif

#define SET_STATE(x) { D_800A872C = (x); D_8009ED18 = 0; }
#define NEXT_STATE() { D_8009ED18 = 0; D_800A872C++; }

/* func_800EA774_ovl1 - name: runSaveMenu(state)
 *
 * One frame of overlay 1's state machine for the save, load and Controller Pak screens (inferred): state is
 * D_800A872C, D_8009ED18 counts the frames in it (SET_STATE and NEXT_STATE reset it). Each case draws its screen and
 * picks the next state; many call the menus' functions of overlay 3.
 *
 * Worth knowing:
 *   - func_80130B38_ovl3 is defined void, and case 0x32 reads the value its last call left in v0.
 */
void func_800EA774_ovl1(s32 arg0) {
    s32 r;
    s32 v;

    if (D_8009ED18 >= 0x7FFF) {
        D_8009ED18 = 0x7FFF;
    }
    func_800DD668_ovl1(D_8009ED18, 0x190, 0x28);
    D_80104C00 = -1;
    D_80104C04 = 0;
    switch (arg0) {
    case 0x61:
#ifdef TARGET_PC /* PC: D_80106438 is an array of 4: its entry 0 by index */
        D_80106444 = D_80106440 = D_8010643C = D_80106438[0] = -1;
#else
        D_80106444 = D_80106440 = D_8010643C = D_80106438 = -1;
#endif
        D_801056D0 = -0x100;
        D_80104C00 = 0x40C;
        SET_STATE(0x62);
        break;
    case 0x62:
#ifdef TARGET_PC /* PC: D_80106438 is an array of 4: its entry 0 by index */
        D_80106444 = D_80106440 = D_8010643C = D_80106438[0] = -1;
#else
        D_80106444 = D_80106440 = D_8010643C = D_80106438 = -1;
#endif
        if (D_800A10D4 != 0) {
            func_800E883C_ovl1(0x12);
        } else {
            func_800E883C_ovl1(0x11);
        }
        break;
    case 0x46:
        if (D_8009ED18 == 1) {
            D_80104C00 = 0x40C;
        }
        if (D_8009ED18 >= 0x10) {
            D_8009ED18 = 0;
            D_80104BF0 = 1;
            D_800A872C++;
        } else {
            D_801056D0 = -D_8009ED18 * 8;
        }
        break;
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
        if (func_800E8BBC_ovl1() != 0) {
            SET_STATE(0x4F);
        }
        break;
    case 0x4F:
        if (D_800A9418 == -2) {
            SET_STATE(0x50);
            D_800A9418 = 0;
        } else if (D_8009ED18 >= 0x10) {
            func_800E8F74_ovl1();
            D_801056D0 = 0;
            if (D_801581C0 == 0) {
                D_800A872C = 0;
            }
            D_8009ED18 = 0;
        } else {
            if (D_8009ED18 == 1) {
                D_80104C00 = 0x414;
            }
            D_801056D0 = D_8009ED18 * 8 - 0x80;
        }
        break;
    case 0x50:
        D_80104BF4 = func_800E543C_ovl1(0);
        D_80104BF8 = 0;
        if (D_800A9418 != 0) {
            func_800E511C_ovl1();
            D_801056D0 = -0x80;
        } else {
            D_801056D0 = -0x80;
        }
        func_800E4F80_ovl1(D_80104BF8);
        if (func_800E51C8_ovl1() != 0) {
            D_800A93C4 = 0;
        } else {
            D_800A93C4 = -1;
        }
        NEXT_STATE();
        break;
    case 0x51:
        if (!((D_80104BF4 == 10) | (D_80104BF4 == 3)) && !((D_80104BF4 == 4) | (D_80104BF4 == 11))) {
            func_800E91D0_ovl1(0);
        }
        NEXT_STATE();
        break;
    case 0x52:
        if (((D_80104BF4 == 10) | (D_80104BF4 == 3)) || ((D_80104BF4 == 4) | (D_80104BF4 == 11))) {
            D_800A872C = 0x47;
            D_800A9418 = -2;
            D_8009ED18 = 0;
            D_800A10D4 = 0;
            D_800A93C4 = D_80104BF4 | 0x100;
        } else {
            func_800E947C_ovl1();
        }
        break;
    case 0x53:
        func_800E9788_ovl1();
        break;
    case 0x54:
        func_800E98A0_ovl1();
        break;
    case 0x55:
        if (D_8009ED18 >= 0x18) {
            D_801056D0 = 0;
            SET_STATE(0);
        } else {
            D_801056D0 = D_8009ED18 * 8 - 0xC0;
        }
        break;
    case 1:
        if (func_800E87E0_ovl1(-0xFF, 0x10) == 0) {
            D_800A8730 = func_800EA5F0_ovl1();
#ifdef TARGET_PC
            /* PC: +0x54 holds the current match's row number in D_800F8FA4, not its address */
            if (D_800A9578 == 8 && !(D_800F8FA4[D_80097EC0.matchRow].unk10 & 8)) {
#else
            if (D_800A9578 == 8 && !(D_80097EC0.unk54->unk10 & 8)) {
#endif
                D_800457A0 = -9;
            } else {
                D_800457A0 = -2;
            }
            D_800457A6 = 0x2A;
        }
        break;
    case 0x69:
        D_80106260 = -1;
        if (func_800E87E0_ovl1(-0xFF, 0x20) == 0) {
            D_800457A0 = -5;
            D_800457A6 = 0x2A;
            D_800A872C = 0;
        }
        break;
    case 0x6B:
        if (func_800E87E0_ovl1(0xFF, 0x20) == 0) {
            D_800457A0 = D_800A10D4;
            D_800A10D4 = 0;
            D_800457A6 = 0;
            D_800A872C = 0;
        }
        break;
    case 0x23:
        if (func_800E87E0_ovl1(-0xFF, 0x10) == 0) {
            D_800457A0 = -4;
            D_800457A6 = 0xF;
            D_800A10EC = 0;
        }
        break;
    case 0x3E:
        SET_STATE(0x3F);
        break;
    case 0x3F:
        func_800DD5A4_ovl1(0xA00, 0xF0, 0x78, 0, 4);
        if (D_8009ED18 == 5) {
            func_800173C0(0x400);
        }
        if (func_800E8A14_ovl1(0) != 0) {
            SET_STATE(0x45);
            D_800457A4 = 0x15;
        }
        break;
    case 0x45:
        SET_STATE(0);
        D_800457A4 = 0x15;
        break;
    case 0x5D:
        if (D_800A9418 != 0) {
#ifdef TARGET_PC /* PC: D_80106450 is an array of 4: its entry 0 by index */
            D_80106450[0] = 0;
#else
            D_80106450 = 0;
#endif
            D_80106454 = 0;
            D_80106458 = 0;
            D_8010645C = 0;
        }
        func_800E9D48_ovl1(0);
        if (D_8009ED18 >= 8) {
            SET_STATE(0);
        }
        break;
    case 0x5E:
        func_800E9D48_ovl1(0);
        break;
    case 0x5F:
        func_800E9D48_ovl1(0);
        SET_STATE(0x60);
        break;
    case 0x60:
        func_800E9D48_ovl1(0);
        if (func_80118064_ovl3() == 0) {
            if (D_800A93C4 == -2) {
#ifdef TARGET_PC /* PC: D_80106450 is an array of 4: its entry 0 by index */
                D_80106450[0] = 0;
#else
                D_80106450 = 0;
#endif
                D_80106454 = 0;
                D_80106458 = 0;
                D_8010645C = 0;
                SET_STATE(0x23);
                D_800A93C4 = 0;
            } else {
#ifdef TARGET_PC /* PC: D_801064B0 is an array of 4: its entry 0 by index */
                D_801056E0 = D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -1;
#else
                D_801056E0 = D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
#endif
                if (D_800A93C4 >= 0) {
                    D_800457A4 = D_800A93C4;
                }
                SET_STATE(0);
                D_800A93C4 = 0;
            }
        }
        break;
    case 0x59:
#ifdef TARGET_PC /* PC: D_801064B0 is an array of 4: its entry 0 by index */
        D_801056E0 = D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -0xD;
#else
        D_801056E0 = D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -0xD;
#endif
        D_80104CD0 = 0;
        D_80105814 = 0;
        SET_STATE(0x5A);
        if (D_800A93C4 < 0) {
            func_800E99D0_ovl1(D_800A10D4);
        } else {
            func_800E99D0_ovl1(D_80106678[D_800A10D4]);
        }
        func_801409E0_ovl3(1, 0xA01, 7);
        func_801409E0_ovl3(2, 0xA01, 6);
        D_80104C00 = 0x401;
        break;
    case 0x5A:
        if (D_8009ED18 >= 8) {
            func_800E9CA0_ovl1();
            SET_STATE(0x5B);
        }
        break;
    case 0x5B:
        func_800E9CA0_ovl1();
        r = D_800A10D4;
        if (D_800A93C4 > 0) {
            if ((D_80106640 & 0x800) && D_800A10D4 != 0) {
                D_800A10D4--;
            } else if ((D_80106640 & 0x400) && D_800A10D4 < D_800A93C4 - 1) {
                D_800A10D4++;
            }
            if (r != D_800A10D4) {
                func_800E9C50_ovl1(D_800A10D4);
                D_80104C00 = 0x404;
            }
        }
        if (func_80118064_ovl3() == 0 && D_800A10D4 == r) {
            if (D_8010663E & 0xD002) {
                SET_STATE(0x5C);
                D_80104C00 = 0x403;
            } else if (D_8010663C & 0x2000) {
                D_800F295C = 0xA0;
            } else {
                D_800F295C = 0;
            }
        }
        break;
    case 0x5C:
        func_800E9CA0_ovl1();
        D_800F295C = 0;
        if (D_8009ED18 >= 8) {
            D_800457A4 = D_800A9418;
            SET_STATE(0);
            if (D_8015832C > 0) {
                D_8015832C--;
            }
#ifdef TARGET_PC /* PC: D_801064B0 is an array of 4: its entry 0 by index */
            D_801056E0 = D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -1;
#else
            D_801056E0 = D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
#endif
            if (D_800A93C4 < 0) {
                func_8014419C_ovl3(3);
            } else {
                func_8014419C_ovl3(1);
            }
        }
        break;
    case 0x56:
        if (func_800E87E0_ovl1(-0x80, 0x10) == 0) {
            NEXT_STATE();
        }
        break;
    case 0x57:
        if (D_8010663E & 0xD002) {
            NEXT_STATE();
        }
        break;
    case 0x58:
        if (func_800E87E0_ovl1(0, 0x10) == 0) {
            SET_STATE(0);
        }
        break;
    case 0x64:
        D_80104C00 = 0x40C;
        D_800A872C = 0x65;
        D_800A93C4 = 1;
        break;
    case 0x65:
        if (!(D_8010663C & 0x2000)) {
            D_800A93C4 = 0;
        }
        func_800EA5D0_ovl1(D_800A10D4);
        if (D_8009ED18 >= 8) {
            D_800A872C = 0x66;
        }
        break;
    case 0x66:
        func_800EA5D0_ovl1(D_800A10D4);
        r = 0;
        if (D_800A93C4 != 0) {
            if (!(D_8010663C & 0x2000)) {
                r = 1;
            }
        } else if (D_8010663E & 0xF000) {
            r = 1;
        }
        if (r != 0) {
            D_800A872C = 0x68;
            func_801453D4_ovl3();
            D_80104C00 = 0x414;
        }
        break;
    case 0x68:
        if (D_8009ED18 >= 4) {
            D_801056D0 = 0;
            SET_STATE(0);
        }
        break;
    case 0x2F:
        if (func_800E87E0_ovl1(-0xC0, 0x10) == 0) {
            SET_STATE(0x30);
            if (D_800A9418 & 1) {
                D_80106610 = 0;
            } else {
                D_80106610 = 1;
            }
            func_80145FC4_ovl3(D_80104C08);
            D_800A93C4 = func_800EA368_ovl1();
        }
        break;
    case 0x30:
        r = func_800EA24C_ovl1();
        if (r != 0) {
            if (r < 0) {
                func_801091F0_ovl3();
#ifdef TARGET_PC
                /* PC: the N64 steps through D_800A84F8's 8-byte entries by its names for +6 and +7 (SaveEntry). */
                D_800A958E = D_800A84F8[D_800A1114].unk6;
                D_800A9590 = D_800A84F8[D_800A1114].unk7;
#else
                D_800A958E = D_800A84FE[D_800A1114 * 8];
                D_800A9590 = D_800A84FF[D_800A1114 * 8];
#endif
                D_800A872C = 0x36;
            } else if (D_800A93C4 >= 0) {
                if (D_800A9418 & 2) {
                    func_800EA46C_ovl1();
                    D_800A872C = 0x33;
                } else {
                    func_801100B4_ovl3(D_800A93C4);
                    D_800457A4 = func_8013B24C_ovl3(3, 0, D_800A10D4, 0, D_800457A4);
                    D_800A872C = 0;
                }
            } else {
                D_800457A4 = func_80144FE0_ovl3(0x31);
                D_800A872C = 0x31;
            }
            D_8009ED18 = 0;
        }
        break;
    case 0x31:
        func_800EA1F4_ovl1();
        if (func_800E87E0_ovl1(-0xFF, 0x10) == 0 && func_800E8A14_ovl1(0) != 0) {
            if (D_800A9418 & 2) {
                func_800EA46C_ovl1();
            }
            SET_STATE(0x32);
        }
        break;
    case 0x32:
        if (D_8009ED18 >= 0x20) {
            if (D_800A9418 & 8) {
                if (D_800457A4 < 0) {
                    D_800457A4 = 0xF;
                }
            } else {
                D_800457A4 = func_80130B38_ovl3(D_800A93C4, D_80104C08);
            }
            if (D_800A872C == 0x32) {
                D_800A872C = 0x36;
            }
            D_8009ED18 = 0;
        }
        break;
    case 0x33:
        if (func_800E87E0_ovl1(-0xFF, 0x10) == 0) {
            SET_STATE(0x34);
            D_800A9418 |= 8;
        }
        break;
    case 0x34:
        func_800EA474_ovl1();
        if (func_800E8A14_ovl1(0) != 0) {
            SET_STATE(0x32);
        }
        break;
    case 0x36:
        if (func_800E87E0_ovl1(0, 0x10) == 0) {
            SET_STATE(0);
        }
        break;
    case 0x29:
    case 0x2C:
        func_800EF258_ovl1();
        if (func_800E87E0_ovl1(0xFF, 0x10) == 0) {
            D_800457A0 = -8;
            D_800457A6 = 0x17;
            D_800A93C4 = 0;
        }
        break;
    case 0x2A:
        switch (D_800A93C4) {
        case 0:
            if (func_800E87E0_ovl1(-0xFF, 0x10) == 0) {
                D_800A93C4 = 1;
            }
            break;
        case 1:
            func_800F2860_ovl1(0xA);
            if (func_800E8A14_ovl1(0) != 0) {
                D_800A93C4 = 2;
            }
            break;
        case 2:
            func_800F2860_ovl1(0xA);
            if (func_800E87E0_ovl1(-0x1FF, 0x10) == 0) {
                D_800457A0 = -1;
                D_800457A6 = D_800A9460;
                D_800A872C = 0;
                D_801056D0 = 0xFF;
            }
            break;
        }
        break;
    case 0x6D:
        func_800F2860_ovl1(0xB);
        if (func_800E87E0_ovl1(0xFF, 8) == 0) {
            D_800457A6 = 0;
            D_800457A0 = -3;
            SET_STATE(0);
        }
        break;
    case 0x6F:
        D_801056D0 += 8;
        if (D_801056D0 >= 0) {
            D_801056D0 = 0;
            D_800A872C = 0;
        }
        break;
    case 0x70:
        if (D_8009ED18 >= 6) {
            if (D_801056D0 < -0xFF) {
                D_8009ED18 = 0;
                D_800A872C = 0;
            }
            D_801056D0 -= 0x10;
        }
        if (D_8009ED18 == 0) {
            D_800457A0 = -7;
        }
        break;
    case 0x71:
        D_801056D0 -= 0x40;
        if (D_801056D0 < -0xFE) {
            switch (D_801581C0) {
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1D:
                D_800A3E31 = D_800A9461 = -1;
                break;
            case 0x17:
                D_800A9461 = -1;
                D_800A3E31 = -3;
                break;
            default:
                if (func_801091F0_ovl3() == 2 && D_801581E8 != 0) {
                    D_800A3E31 = D_800A9461 = -1;
                } else {
                    D_800A9461 = D_800A9460 - 2;
                    v = D_800A9460;
                    D_800A3E31 = -v;
                }
                break;
            }
            D_8009ED18 = 0;
            D_800457A4 = 0x29;
            D_800A872C++;
        }
        break;
    case 0x72:
        switch (D_8009ED18) {
        case 1:
#ifdef TARGET_PC /* PC: D_801064B0 is an array of 4: its entry 0 by index */
            D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = D_8015B9E0 = -1;
#else
            D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = D_8015B9E0 = -1;
#endif
            if (D_801581C0 == 0x17) {
                break;
            }
            if (D_801581C0 == 0x19) {
                func_8000A470(D_800BD5A0);
            } else {
                func_8000A4DC(0);
            }
            break;
        case 2:
            D_800457A4 = D_801581C0;
            break;
        default:
            if (D_8009ED18 >= 6) {
                D_801056D0 += 0x40;
                if (D_801056D0 > 0) {
                    D_801056D0 = 0;
                    D_8009ED18 = 0;
                    D_800A872C = 0;
                }
            }
            break;
        }
        break;
    case 0x74:
        D_801056D0 -= 0x40;
        if (D_801056D0 < -0xFE) {
            if (D_801581C0 == 0xF) {
                if (D_801595B2 != 1) {
                    D_800A9578 = 2;
                    func_801392F0_ovl3();
                }
                D_800A3E31 = D_800A9461 = -1;
            } else {
                func_8012D2EC_ovl3(D_800A9460);
                D_800A9461 = 0;
                D_800A3E31 = -2;
            }
            D_800A872C = 0x73;
            D_800457A4 = D_801581C0;
        }
        break;
    case 0x73:
        D_801056D0 += 0x40;
        if (D_801056D0 > 0) {
            D_801056D0 = 0;
            D_8009ED18 = 0;
            D_800A872C = 0;
            D_800457A4 = D_801581C0;
            D_801581C0 = 0;
        }
        break;
    case 0x75:
        if (D_801056D0 < 0) {
            D_801056D0 -= 8;
            if (D_801056D0 < -0xFE) {
                NEXT_STATE();
            }
        } else {
            D_801056D0 += 8;
            if (D_801056D0 >= 0xFF) {
                NEXT_STATE();
            }
        }
        break;
    default:
        func_800E2CAC_ovl1();
        D_800457A0 = -1;
        D_800457A6 = D_800A9460;
        D_800A872C = 0;
        D_801056D0 = 0xFF;
        break;
    }
    if (D_80104C00 >= 0) {
        func_800173C0(D_80104C00);
    }
}
