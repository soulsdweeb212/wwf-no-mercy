#include "common.h"

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
} ItemDef;

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u8 pad4A[0xA];
    s16 unk54;
    u8 pad56[0xC];
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0x20];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    u8 pad6[4];
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    Part *unk14;
    u8 pad18[0x120];
} Menu;

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
} Slot;

typedef struct {
    u8 pad0[0x38];
} Stable;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[2];
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[0x14];
    Stable *unk124;
    Slot unk128[0x32];
} Game;

typedef struct {
    u8 pad0[0x1C4];
    s32 unk1C4;
} S800A8788;

typedef struct {
    u8 pad0[0x34];
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

extern s16 D_8015832C;
extern u16 D_80158218[];
extern Menu D_80158360[];
extern s16 D_800457A4;
extern s32 D_8015B80C;
extern s16 D_8015AA64;
extern s32 D_8015B9E0;
extern s32 D_801064B0[];
extern s16 D_8015A1E2;
extern s32 D_800AA084; /* D_800AA050 + 0x34 */
extern Src D_801062F0;
extern S800A3E48 D_800A3E48;
extern S800A8788 D_800A8788;
extern s32 D_8015820C;
extern s16 D_8015B7C8;
extern Game D_800A9478;
extern s32 D_800BD948; /* D_800BD930 + 0x18 */
extern s32 D_80147F20;
extern s16 D_8015A31C;
extern Stable D_800A9990[];
extern s32 D_8015B9E4;

void bcopy(void *, void *, s32);
void func_80132D88_ovl3(void);
void func_80140D08_ovl3(void);
void func_80133478_ovl3(s32);
void func_801415C0_ovl3(void);
s32 func_8014194C_ovl3(s32);
void func_800E347C_ovl1(void);
s32 func_801091F0_ovl3(void);
s32 func_8010B1C8_ovl3(s32);
s32 func_8000ADFC(s32);
s32 func_8010972C_ovl3(s32);
s32 func_80137318_ovl3(s32, s32);
void func_80109264_ovl3(void);
void func_8010AC5C_ovl3(s32);
void func_80137714_ovl3(s32);
void func_80110DF4_ovl3(s32);
void func_80109324_ovl3(s32);
s32 func_8012FABC_ovl3(s32);
void func_8012D2EC_ovl3(s32);
void func_80135534_ovl3(s32);
void func_80135728_ovl3(s32);
void func_80142780_ovl3(s32);
void func_801430DC_ovl3(s32);
void func_80143698_ovl3(s32);
void func_801445CC_ovl3(s32);
s32 func_8012E2F4_ovl3(s32);
s32 func_8013BABC_ovl3(s32);

/* func_8010B66C_ovl3 - name: goBack(screen)
 *
 * Goes back one screen: pops the back stack (the screen and its chosen entry), does what leaving the current screen
 * needs (per screen: clears the wrestlers on screen, keeps an edited pair row, saves, ...), then what entering the
 * popped screen needs (on the wrestler lists 0x1A and 0x1B: empties the last chosen match slot and goes to the list of
 * the slot before it), and returns the screen to show.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *   back stack   D_80158218, up to 0x40 halfwords (a screen in the low byte, its chosen entry in the high byte),
 *                D_8015832C the number on it; func_8010B5D4_ovl3 pushes, func_8010B66C_ovl3 pops.
 *   screen       one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the
 *                one shown.
 *   entry        one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *                hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - screen is the current screen's record (its entries 8 and 10 are read).
 *   - Called from func_8010DAF8_ovl3 (its MENU_BACK macro) and from func_80111158_ovl3, the menus' input.
 */
s32 func_8010B66C_ovl3(Menu *arg0) {
    s32 old;
    s32 next;
    s32 id;
    s32 n;
    Menu *m;
    Part *p;

    if (D_8015832C > 0) {
        D_8015832C--;
    }
    next = D_80158218[D_8015832C] & 0xFF;
    m = &D_80158360[next];
    m->unk4 = D_80158218[D_8015832C] >> 8;
    p = &m->unk14[m->unk4];
    old = 0;
    switch (D_800457A4) {
    case 0x11:
        func_80132D88_ovl3();
        break;
    case 0x1F:
        if (D_8015B80C != 2) {
            func_80140D08_ovl3();
        }
    case 0x20:
        if (arg0->unk14[8].unk62 != 0) {
            D_8015AA64 = 8;
            func_80133478_ovl3(0x20);
            D_8015B9E0 = 0x403;
            return 0x20;
        }
        func_801415C0_ovl3();
    case 0x21:
        if (D_8015B80C != 4 && D_8015B80C != 2) {
            D_8015B80C = 1;
        }
        D_801064B0[0] = D_801064B0[1] = D_801064B0[2] = D_801064B0[3] = -1;
        break;
    case 0x19:
        if (next != D_800457A4) {
            D_8015A1E2 = 0;
            D_801064B0[0] = D_801064B0[1] = D_801064B0[2] = D_801064B0[3] = -1;
        }
        break;
    case 0xB:
        if (arg0->unk14[10].unk62 == 0x800) {
            bcopy(&D_801062F0, &D_800A3E48.unk68[D_800AA084], 0x34);
            next = func_8014194C_ovl3(0x5117);
        } else {
            D_800AA084 = -1;
        }
        break;
    case 0x10:
        switch (D_800A8788.unk1C4) {
        case 1:
            D_800A8788.unk1C4 = 0;
            next = func_8014194C_ovl3(0x5118);
            break;
        case 0:
            if (D_8015820C != 0) {
                D_8015820C--;
                next = func_8014194C_ovl3(0x5119);
            }
            break;
        }
        break;
    case 0xD:
        if ((D_80158360[D_800457A4].unkA & 7) == 1) {
            func_800E347C_ovl1();
        }
        break;
    case 0x1A:
    case 0x1B:
        D_801064B0[0] = D_801064B0[1] = D_801064B0[2] = D_801064B0[3] = -1;
        break;
    case 0x25: /* empty cases: they make the ROM's jump table this long */
        break;
    }
    id = p->unk64->unk12;
    D_8015B7C8 = 0;
    switch (next) {
    case 2:
        func_8012D2EC_ovl3(2);
        break;
    case 0x1A:
    case 0x1B:
        p->unk54 = 0xFF;
        p->unk48 = 0;
        if (D_800AA084 >= 0 && D_800457A4 != 0x1A && D_800457A4 != 0x1B && func_801091F0_ovl3() != 3 && !(D_800A9478.unk104 & 0x200)) {
            D_800A9478.unk128[D_800A9478.unk10A].unk0 = -1;
            if (D_800A9478.unk104 & 2) {
                D_800BD948 = 1;
            } else {
                D_800BD948 = D_800A9478.unk10A - 2;
            }
        } else {
            D_800A9478.unk128[D_800BD948].unk0 = -1;
            old = D_800BD948;
            D_800BD948--;
        }
        if (D_800457A4 == 0x1E) {
            D_800BD948 = 0;
            break;
        }
        if (D_800457A4 == 0x1A || D_800457A4 == 0x1B) {
            s32 k = func_8010B1C8_ovl3(D_800BD948);

            if (k != func_8010B1C8_ovl3(old)) {
                D_80147F20 = 0;
                next = (D_800457A4 == 0x1A) ? 0x1B : 0x1A;
            } else {
                n = func_8000ADFC(D_800A9478.unk128[D_800BD948].unk0);
                if (n != D_800A9478.unk10E) {
                    next = func_8010972C_ovl3(n);
                } else {
                    next = D_800457A4;
                }
            }
        } else {
            next = 0x1A;
            D_8015A31C = 0;
        }
        m = &D_80158360[next];
        D_800A9478.unk10E = func_8000ADFC(D_800A9478.unk128[D_800BD948].unk0);
        D_800A9478.unk10C = func_80137318_ovl3(D_800A9478.unk10E, D_800A9478.unk128[D_800BD948].unk0);
        D_800A9478.unk124 = &D_800A9990[D_800A9478.unk10E];
        if (D_800BD948 == 0) {
            func_80109264_ovl3();
        } else {
            func_8010AC5C_ovl3(D_800BD948);
        }
        func_80137714_ovl3(next);
        if (D_800AA084 >= 0) {
            func_80110DF4_ovl3(0);
        }
        func_80109324_ovl3(D_80147F20);
        m->unk4 = D_800A9478.unk10C;
        m->unk14[9].unk62 = m->unk14[m->unk4].unk62;
        D_8015B9E4 = func_8010B1C8_ovl3(D_800BD948);
        D_8015B7C8 = 1;
        break;
    case 9:
        D_800BD948 = 0;
        break;
    case 0x10:
        if (id == 0x45C && D_800A8788.unk1C4 == 0x40 && D_800457A4 == next) {
            func_8012FABC_ovl3(-0x45C);
        }
        break;
    case 0x19:
        if (next == D_800457A4) {
            func_80135534_ovl3(1);
        } else if (D_800457A4 != 0x19 && D_800BD948 == 0) {
            func_80135728_ovl3(1);
        }
        break;
    case 0x1D:
        m->unkA = 0;
        break;
    case 0x21:
        switch (id) {
        case 0x438:
            func_80142780_ovl3(-2);
            break;
        case 0x436: /* empty: the ROM's compare tree has a third value below 0x437 */
            break;
        case 0x437:
            func_801430DC_ovl3(0);
            break;
        }
        break;
    case 0x22:
        func_80143698_ovl3(-id);
        break;
    case 0x23:
        func_801445CC_ovl3(-id);
        break;
    case 8:
        if (D_800457A4 != 0x19) {
            func_8012E2F4_ovl3(0);
        }
        break;
    case 0xB:
        if (D_800457A4 == next) {
            next = func_8013BABC_ovl3(0xD);
        } else if (D_800457A4 == 0xD) {
            D_800AA084 = -1;
        }
        break;
    }
    if (next != D_800457A4) {
        D_80158360[next].unkE = 0x88;
        D_80158360[next].unk12 = 0x10;
    }
    return next;
}
