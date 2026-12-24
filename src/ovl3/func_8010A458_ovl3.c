#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
} S8009ED0C;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S800BD930;

typedef struct {
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0x38];
} Row;

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
} Slot;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    s8 unk101;
    u8 pad102[2];
    s32 unk104;
    u8 pad108[2];
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0xA];
    Row *unk124;
    Slot unk128[50];
} S800A9478;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10CC;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} S800A93C8;

typedef struct {
    u8 pad0[0x6C];
    s32 unk6C;
} S800A9358;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x12C];
} Menu;

extern S8009ED0C D_8009ED0C;
extern s32 D_8015B9E0;
extern s32 D_80106138;
extern S800BD930 D_800BD930;
extern s16 D_8015832C;
extern s16 D_8015B7C8;
extern s32 D_80104CFC;
extern s32 D_80158150;
extern s32 D_800F295C;
extern s16 D_801581C0;
extern s32 D_8015B80C;
extern s32 D_801581B0;
extern s16 D_800457A4;
extern s16 D_800457A6;
extern S800A945C D_800A945C;
extern S800A9478 D_800A9478;
extern s32 D_80147F2C;
extern s32 D_801056D0;
extern s8 D_801581E8;
extern Row D_800A9990[];
extern s32 D_800A10EC; /* D_800A10E4 + 8 */
extern s32 D_80097EC0;
extern S800A10CC D_800A10CC;
extern S800A93C8 D_800A93C8;
extern S800A9358 D_800A9358;
extern S800A84F0 D_800A84F0;
extern s32 D_80158164;
extern s32 D_8015B810;
extern s32 D_801582C0;
extern Menu D_80158360[];
extern s32 D_80106518;
extern s8 D_800F2970;

void func_8010D874_ovl3(s32);
void func_800E2BC0_ovl1(s32);
void func_80109264_ovl3(void);
void func_801091FC_ovl3(void);
void func_80135728_ovl3(s32);
void func_8010A894_ovl3(void);
s32 func_80138360_ovl3(void);
s32 func_80109EF8_ovl3(s32);
s32 func_801091F0_ovl3(void);
s32 func_8010A2E8_ovl3(void);
s32 func_8010B05C_ovl3(void);
s32 func_80140104_ovl3(s32);
s32 func_8014000C_ovl3(s32);
void func_800E1FE0_ovl1(s32, s32);
void func_80144FF0_ovl3(void);
void func_80146180_ovl3(void);
void func_80146610_ovl3(s32);

/* func_8010A458_ovl3 - name: pickFirstScreen()
 *
 * Sets the menus' state when they start: clears the back stack and many flags, then, for D_800457A6 0, 2, 3 or 4 (a
 * fresh start, inferred), resets the match settings D_800A9478 (mode 0, rules 0, 8 slots, every slot empty) and picks
 * screen D_800457A6 (screen 0 with D_800A945C + 4 = 2 for 0); otherwise (a return, inferred) picks the screen by
 * D_800A10EC and the rule flags (func_8010A2E8_ovl3, func_80140104_ovl3 or func_8014000C_ovl3 with
 * func_8010B05C_ovl3's answer). Starts the music for that screen (func_800E1FE0_ovl1) and sets D_800A945C + 5, then
 * sets up overlay 3's objects once (func_80146180_ovl3, func_80146610_ovl3(0); D_800F2970).
 *
 * Terms:
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   back stack  D_80158218, up to 0x40 halfwords (a screen in the low byte, its chosen entry in the high byte),
 *               D_8015832C the number on it; func_8010B5D4_ovl3 pushes, func_8010B66C_ovl3 pops.
 *   screen      one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *               shown.
 *
 * Worth knowing:
 *   - D_800A9478 + 0x124 gets the address of D_800A9990's row D_800A9478 + 0x10E (an address in an s32 field).
 */
void func_8010A458_ovl3(void) {
    s32 i;

    D_8015B9E0 = -1;
    D_8009ED0C.unk10 = 3;
    D_80106138 = 0;
    D_800BD930.unk18 = 0;
    D_8015832C = 0;
    D_8015B7C8 = 1;
    D_80104CFC = 0;
    D_80158150 = 0;
    D_800F295C = 0;
    D_801581C0 = 0;
    D_8015B80C = 0;
    D_801581B0 = -1;
    func_8010D874_ovl3(0);
    if (D_800457A6 == 0 || D_800457A6 == 2 || D_800457A6 == 3 || D_800457A6 == 4) {
        if (D_800457A6 == 0) {
            D_800A945C.unk4 = 2;
            D_800457A4 = 0;
            D_800A9478.unk10E = 0;
            D_80147F2C = 1;
        } else {
            D_800457A4 = D_800457A6;
            D_800A945C.unk4 = D_800457A6;
        }
        D_801581E8 = 0;
        D_801056D0 = 0xFF;
        D_800A9478.unk10C = 0;
        D_800A9478.unk110 = 0;
        D_800A9478.unk118 = 0;
        D_800A9478.unk116 = 0;
        D_800A9478.unk112 = 8;
        D_800A9478.unk100 = 0;
        D_800A9478.unk104 = 0;
        D_800A9478.unk124 = &D_800A9990[D_800A9478.unk10E];
        for (i = 0; i < 50; i++) {
            D_800A9478.unk128[i].unk0 = -1;
        }
        func_800E2BC0_ovl1(0x4B);
        func_80109264_ovl3();
        func_801091FC_ovl3();
        func_80135728_ovl3(0);
        D_800A9478.unk10A = 8;
        D_800A10EC = 0;
    } else {
        D_800A10CC.unk8 = 0;
        D_800A93C8.unk50 = 0;
        D_800A9358.unk6C = 0;
        D_8009ED0C.unkC = 0;
        D_800A84F0.unk23C = 0;
        D_80158164 = -1;
        if (D_80097EC0 & 0x8000000) {
            D_801056D0 = 0;
        } else {
            D_801056D0 = 0xFF;
        }
        if (D_800A10EC == 0) {
            D_800457A4 = func_8010A2E8_ovl3();
        } else {
            func_8010A894_ovl3();
            D_8015B810 = func_80138360_ovl3();
            D_801582C0 = func_80109EF8_ovl3(D_800A10EC);
            if ((D_80097EC0 & 0x8000000) && (!(D_800A9478.unk104 & 0x80000) || D_800A9478.unk112 != 2)) {
                D_800457A4 = func_8010A2E8_ovl3();
            } else if (D_800A9478.unk104 & 0x20) {
                D_800457A4 = func_8010A2E8_ovl3();
            } else if (D_800A9478.unk104 & 0x200) {
                if (func_801091F0_ovl3() == 8) {
                    D_800457A4 = func_8010A2E8_ovl3();
                } else {
                    D_800457A4 = func_80140104_ovl3(func_8010B05C_ovl3());
                }
            } else {
                D_800457A4 = func_8014000C_ovl3(func_8010B05C_ovl3());
                D_800A84F0.unk23C = 0x5D;
                D_800A93C8.unk50 = -2;
                D_8009ED0C.unkC = 0;
                D_80158360[D_800457A4].unkA = 1;
            }
        }
    }
    switch (D_800457A4) {
    case 2:
        func_800E1FE0_ovl1(0x32, 0x34);
        D_800A945C.unk5 = 0;
        break;
    case 3:
    case 0x17:
    case 0x18:
        func_800E1FE0_ovl1(0x32, 0x35);
        D_800A945C.unk5 = 1;
        break;
    case 4:
        func_800E1FE0_ovl1(0x32, 0x36);
        D_800A945C.unk5 = 2;
        break;
    default:
        func_800E1FE0_ovl1(0xC, 1);
        D_800A945C.unk5 = -1;
        break;
    }
    D_80106518 = -1;
    func_80144FF0_ovl3();
    if (D_800F2970 == 0) {
        func_80146180_ovl3();
        func_80146610_ovl3(0);
        D_800F2970++;
    }
}
