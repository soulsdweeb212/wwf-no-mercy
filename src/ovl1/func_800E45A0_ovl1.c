#include "common.h"

typedef struct {
    u8 a[4][0x44];
    u8 sum[4];
} RecA;

#ifdef TARGET_PC
/* PC: the options at +0x12 to +0x14 lie in D_800A946E, which the main program's files name as a variable of its own,
 * so on the PC this view of D_800A945C ends before it and the code reaches them through D_800A946E (docs/port.md,
 * "Names inside other objects"). */
typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
} S800A945C;
extern u8 D_800A946E[3];
#else
typedef struct {
    u8 pad0[0xC];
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

typedef struct {
    u8 pad0[4];
    u8 unk4[4][9];
} S800A875C;

typedef struct {
    u8 pad0[0x6E84];
    u8 unk6E84[0xF][0xE];
} Big;

void bzero(void *, s32);
void func_8000B004(void);
void func_8000B1FC(void);
void func_8000B250(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares these five functions */
s32 func_8000B4B8(s32, s32);
s32 func_8000B560(s32);
void func_800E27A0_ovl1(u8 *, u8 *, u8);
void func_800E299C_ovl1(u8 *, s32);
void func_800E2AC0_ovl1(u8 *, s32);
#endif
void func_800E2B0C_ovl1(u8 *);
void func_800E2B44_ovl1(s32, u8 *);
void func_800E2C7C_ovl1(void);
void func_800E3020_ovl1(void);
extern S800A875C D_800A875C;
extern S800A945C D_800A945C;
extern u8 D_800F5E04[];
extern u8 D_800F5E14[];
extern u8 *D_800F6134;

/* func_800E45A0_ovl1 - name: resetSaveImage()
 *
 * Fills the flash save image with the game's defaults: every wrestler's costumes and records, the options and rules
 * (D_800F5E14), the blocks at 0x6B67 (func_800E2C7C_ovl1 afterwards), 0x6B83, the teams (func_800E3020_ovl1), the 14
 * fields records (from the built-in ones), and clears or marks empty (0xFF) the rest.
 */
void func_800E45A0_ovl1(void) {
    u8 sp10[0x10];
    RecA *rec = (RecA *)D_800F6134;
    s32 i;
    s32 j;

    for (i = 1; i < 0x54; i++, rec++) {
        for (j = 0; j < 4; j++) {
            func_800E299C_ovl1(rec->a[j], func_8000B4B8(i, j));
        }
    }
    for (i = 0; i < 0x13; i++) {
        func_800E2AC0_ovl1(D_800F6134 + (i * 0xDC + 0x5AF0), func_8000B560(i + 0x41));
    }
#ifdef TARGET_PC
    /* PC: the first six of the seven defaults go to +0xC to +0x11 of D_800A945C, the seventh and the two zeros to
     * D_800A946E's three bytes (see above). */
    for (i = 0; i < 6; i++) {
        (&D_800A945C.unkC)[i] = D_800F5E14[i];
    }
    D_800A946E[0] = D_800F5E14[6];
    D_800A946E[1] = 0;
    D_800A946E[2] = 0;
#else
    for (i = 0; i < 7; i++) {
        (&D_800A945C.unkC)[i] = D_800F5E14[i];
    }
    D_800A945C.unk13 = 0;
    D_800A945C.unk14 = 0;
#endif
    {
        u8 *p = D_800F6134;
#ifdef TARGET_PC
        /* PC: the options at +0x12 to +0x14 are D_800A946E's three bytes (see above). */
        u32 x = (D_800A945C.unkC & 7) | ((D_800A945C.unkD & 1) << 3) | ((D_800A945C.unkE & 1) << 4) | ((D_800A945C.unkF & 1) << 5) |
            ((D_800A945C.unk10 & 1) << 6) | ((D_800A945C.unk11 & 7) << 7) | ((D_800A946E[0] & 3) << 10) |
            ((D_800A946E[1] & 0xF) << 12) | ((D_800A946E[2] & 3) << 16);
#else
        u32 x = (D_800A945C.unkC & 7) | ((D_800A945C.unkD & 1) << 3) | ((D_800A945C.unkE & 1) << 4) | ((D_800A945C.unkF & 1) << 5) |
            ((D_800A945C.unk10 & 1) << 6) | ((D_800A945C.unk11 & 7) << 7) | ((D_800A945C.unk12 & 3) << 10) |
            ((D_800A945C.unk13 & 0xF) << 12) | ((D_800A945C.unk14 & 3) << 16);
#endif

        p[0x6B58] = x;
        p[0x6B59] = x >> 8;
        p[0x6B5A] = x >> 16;
    }
    for (i = 0; i < 4; i++) {
        u8 *p;
        u32 x;

        func_800E2B0C_ovl1(D_800A875C.unk4[i]);
        p = D_800F6134 + (i * 3 + 0x6B5B);
        x = (D_800A875C.unk4[i][0] & 7) | ((D_800A875C.unk4[i][1] & 7) << 3) | ((D_800A875C.unk4[i][2] & 7) << 6) |
            ((D_800A875C.unk4[i][3] & 7) << 9) | ((D_800A875C.unk4[i][4] & 7) << 12) | ((D_800A875C.unk4[i][5] & 7) << 15) |
            ((D_800A875C.unk4[i][6] & 7) << 18) | ((D_800A875C.unk4[i][7] & 7) << 21);
        p[0] = x;
        p[1] = x >> 8;
        p[2] = x >> 16;
    }
    bzero(D_800F6134 + 0x6B67, 0x19);
    func_800E2C7C_ovl1();
    D_800F6134[0x6B83] = 0;
    *(s32 *)(D_800F6134 + 0x6B84) = 0;
    func_8000B1FC();
    func_8000B004();
    func_800E3020_ovl1();
    func_8000B250();
    for (i = 0; i < 0xE; i++) {
        func_800E2B44_ovl1(i, sp10);
        func_800E27A0_ovl1(D_800F6134 + (i * 4 + 0x6E28), sp10, D_800F5E04[i]);
    }
    func_800E2B44_ovl1(1, sp10);
    bzero(D_800F6134 + 0x7018, 0x10A);
    bzero(D_800F6134 + 0x6E60, 0xF9);
    D_800F6134[0x6F56] = 0xFF;
    for (i = 0; i < 0xF; i++) {
        ((Big *)D_800F6134)->unk6E84[i][0] = 0xFF;
    }
    bzero(D_800F6134 + 0x6F90, 0x88);
    D_800F6134[0x6F91] = 0xFF;
    for (i = 0; i < 0x18; i++) {
        u8 *p = i * 4 + 0x6BD0 + D_800F6134;

        for (j = 0; j < 4; j++) {
            p[j] = 0xFF;
        }
    }
    bzero(D_800F6134 + 0x6D5C, 0xC4);
}
