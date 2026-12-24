#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_801581C0_ovl3, D_8015832C_ovl3 and
 * D_8015B9E0_ovl3 (they lie where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one
 * variable each. */
#define D_80158360 D_80158360_ovl3
#define D_801581C0 D_801581C0_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry, MenuEntryDef and MenuScreen; D_801595B2, D_80158155,
 * D_80158156, D_80158157 are places inside other objects (docs/port.md, "Names inside other objects"). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#define D_801595B2 (D_80158360[15].unkA)
#define D_80158155 (D_80158154[1])
#define D_80158156 (D_80158154[2])
#define D_80158157 (D_80158154[3])
#else
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    u8 pad52[4];
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    u8 pad7E[0xA];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    s8 unk101;
    u8 pad102[2];
    s32 unk104;
    u16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[6];
    Slot unk128[50];
} Game;

typedef struct {
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0x24BD];
    s8 unk24BD;
} S800A1974;

typedef struct {
    u8 pad0[0x70];
    u8 unk70[0xC];
} S800A9FD4;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Career;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

typedef struct {
    u8 pad0[0x1290];
    s8 unk1290;
} S800A4480;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xB];
    u8 unkF[0x13];
} Team;

typedef struct {
    u8 pad0[0xD0];
    u8 unkD0;
    u8 padD1[7];
    Team unkD8[15];
} S800BD4D0;

typedef struct {
    u8 pad0[0xD];
    u8 unkD;
} Work;

extern s16 D_800457A4;
extern s16 D_800457A6;
extern s32 D_80097EC0;
extern s32 D_800A10D4; /* D_800A10CC + 8 */
extern Work D_800A10E4;
#ifdef TARGET_PC /* PC: the s8 at D_800A1974 + 0x24BD is the variable D_800A3E31 (D_800A1974 ends at + 0x244C) */
extern s8 D_800A3E31;
#else
extern S800A1974 D_800A1974;
#endif
#ifdef TARGET_PC /* PC: the s8 at D_800A4480 + 0x1290 is the variable D_800A5710 (as func_801392F0_ovl3 names it) */
extern s8 D_800A5710;
#else
extern S800A4480 D_800A4480;
#endif
#ifdef TARGET_PC /* PC: the s32 at D_800A84F0 + 0x23C is the variable D_800A872C (as func_800E91A0_ovl1) */
extern s32 D_800A872C;
#else
extern S800A84F0 D_800A84F0;
#endif
extern S800A945C D_800A945C;
#ifdef TARGET_PC /* PC: D_800A9460 is +4 of D_800A945C, this file's view's unk4 (pc_rules 3.8) */
#define D_800A9460 (D_800A945C.unk4)
#else
extern s8 D_800A9460; /* D_800A945C + 4 */
#endif
#ifdef TARGET_PC
/* PC: D_800A946F is the second byte of D_800A946E (u8 [3], as the main program's and overlay 1's files name it). */
extern u8 D_800A946E[3];
#define D_800A946F D_800A946E[1]
#else
extern u8 D_800A946F;
#endif
extern Game D_800A9478;
#ifdef TARGET_PC /* PC: D_800A9FD4 + 0x70 is the fields record D_800AA044 (port_decls.h) */
extern u8 D_800AA044[12];
#else
extern S800A9FD4 D_800A9FD4;
#endif
extern Career D_800AA050;
#ifdef TARGET_PC /* PC: D_800BD4D0 + 0xD8 is the variable D_800BD5A8 (D_800BD4D0 is 0xD0 bytes) */
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern u8 D_800BD5A0; /* D_800BD4D0 + 0xD0 */
extern s32 D_800BD948; /* D_800BD930 + 0x18 */
extern u16 D_80104D08[];
extern s32 D_801056E0;
extern s32 D_801064B0[4];
extern s32 D_80147F20;
extern s32 D_80158150;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158154 (six bytes); the others are places in it (above) */
extern s8 D_80158154;
extern s8 D_80158155;
extern s8 D_80158156;
extern s8 D_80158157;
#endif
#ifdef TARGET_PC
/* PC: D_8015819C is +0x2C of the career record D_80158170 (port_decls.h's CareerRecord), the one variable there. */
extern CareerRecord D_80158170[];
#define D_8015819C (D_80158170[0].unk2C)
#else
extern u8 D_8015819C;
#endif
extern s16 D_801581B4;
extern s16 D_801581C0;
extern s8 D_80158298;
extern s16 D_8015832C;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360; D_801595B2 is a place inside it (above) */
extern Menu D_80158360[];
extern u16 D_801595B2;
#endif
extern s32 D_8015B80C;
extern s32 D_8015B9E0;

#ifdef TARGET_PC
/* PC: the N64 C calls bcopy without a declaration; this is its definition's (src/main/bcopy.c; port.h renames it
 * port_bcopy). */
void *bcopy(const void *src, void *dst, s32 len);
#endif
u8 *func_8000A830(s32, s32);
s32 func_800173C0(s32);
void func_80017C64(s32, s16, s8);
s32 func_8003D7C0(u8 *);
void func_800E2E88_ovl1(void);
#ifdef TARGET_PC
/* PC: the type of its definition: a u8, which the N64 code here reads as the whole register (0 to 255). */
u8 func_800E3960_ovl1(void);
#else
s32 func_800E3960_ovl1(void); /* u8 in its own file; no mask here */
#endif
void func_800E3DD0_ovl1(void);
s32 func_800E53C8_ovl1(s32);
void func_800E91A0_ovl1(s32, s32);
s32 func_800ED0D8_ovl1(void);
s32 func_800ED28C_ovl1(void);
s32 func_800EEFE0_ovl1(Part *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_80109264_ovl3(void);
void func_80109324_ovl3(s32);
s32 func_8010958C_ovl3(s32);
s32 func_8010A19C_ovl3(void);
s32 func_8010A2E8_ovl3(void);
s32 func_8010A89C_ovl3(s32, s32);
s32 func_8010A908_ovl3(s32);
void func_8010ABD8_ovl3(s32, s32, s32);
s32 func_8010B05C_ovl3(void);
s32 func_8010B63C_ovl3(s32);
s32 func_8010B66C_ovl3(Menu *);
s32 func_8010C928_ovl3(void);
void func_8010CC24_ovl3(void);
s32 func_8010D44C_ovl3(Menu *, Part *);
void func_8010D874_ovl3(s32);
void func_8012D2EC_ovl3(s32);
void func_8012D918_ovl3(void);
s32 func_8012DF98_ovl3(void);
void func_8012E2D0_ovl3(s32);
s32 func_8012E2F4_ovl3(s32);
s32 func_8012E670_ovl3(s32);
s32 func_8012E934_ovl3(void);
s32 func_8012E9F0_ovl3(void);
s32 func_8012EB48_ovl3(s32);
void func_8012EC60_ovl3(s32);
s32 func_8012FABC_ovl3(s32);
s32 func_80130718_ovl3(void);
s32 func_801326E0_ovl3(s32);
s32 func_80133270_ovl3(u8 *);
void func_80133478_ovl3(s32);
void func_80134140_ovl3(s32);
void func_801353F8_ovl3(s32);
void func_80135534_ovl3(s32);
void func_80135728_ovl3(s32);
void func_80135EE8_ovl3(void);
s32 func_80136784_ovl3(s32);
s32 func_801370A4_ovl3(void);
s32 func_8013765C_ovl3(s32, Menu *);
void func_801378B8_ovl3(s32);
void func_80137C28_ovl3(s32);
s32 func_801394BC_ovl3(s32);
void func_80139B48_ovl3(void);
s32 func_80139E90_ovl3(s32);
s32 func_8013A0A4_ovl3(s32);
s32 func_8013B5F8_ovl3(s32);
s32 func_8013B988_ovl3(s32);
s32 func_8013BABC_ovl3(s32);
s32 func_8013C91C_ovl3(s32);
s32 func_8013CDC0_ovl3(s32);
s32 func_80140D98_ovl3(s32);
s32 func_8014110C_ovl3(void);
s32 func_8014130C_ovl3(void);
void func_801416A0_ovl3(void);
s32 func_8014194C_ovl3(s32);
void func_80142780_ovl3(s32);
s32 func_80142B48_ovl3(void); /* void in its own file; its v0 is tested here */
void func_801430DC_ovl3(s32);
void func_8014365C_ovl3(void);
s32 func_80143698_ovl3(s32);
void func_801445CC_ovl3(s32);
s32 func_80144A38_ovl3(s32);
s32 func_80144BB8_ovl3(void);

#define MENU_BACK() \
    if (D_8015832C > 0) { \
        D_8015832C--; \
    }

#define CLEAR_PICKS() D_801064B0[0] = D_801064B0[1] = D_801064B0[2] = D_801064B0[3] = -1

/* func_8010DAF8_ovl3 - name: runEntryCode(screen, code, entry)
 *
 * Runs an entry's code, the 0x4xx codes of the menus (some eighty cases): sets the game mode and rules for a kind of
 * match, starts overlay 1's run or create-a-wrestler, saves and loads, and so on. Returns the next screen, or another
 * 0x4xx code to run next (func_8010F0A8_ovl3 runs them until one is not), or 0x200 to go back.
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   back stack  D_80158218, up to 0x40 halfwords (a screen in the low byte, its chosen entry in the high byte),
 *               D_8015832C the number on it; func_8010B5D4_ovl3 pushes, func_8010B66C_ovl3 pops.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - MENU_BACK takes one screen off the back stack; CLEAR_PICKS empties the four wrestlers on screen.
 *   - Case 0x438 tests func_80142B48_ovl3's result, which its N64 definition leaves in v0.
 *   - It calls bcopy without a declaration.
 */
s32 func_8010DAF8_ovl3(Menu *menu, s32 id, Part *part) {
    s32 r = D_800457A4;
    s32 code = -1;
    Part *p = menu->unk14;
    s32 i;
    s32 n;
    s32 man;

    switch (id) {
    case 0x401:
        r = D_800A9460;
        func_8012D2EC_ovl3(r);
#ifdef TARGET_PC /* PC: D_800A3E31, as above */
        D_800A3E31 = 1;
#else
        D_800A1974.unk24BD = 1;
#endif
        D_800A945C.unk5 = D_800A9460 + 4;
        break;
    case 0x402:
        D_800A9460 = 2;
        D_800A9478.unk100 = 0;
        func_80109264_ovl3();
        r = 7;
        func_8010D874_ovl3(0);
        code = 0x402;
        break;
    case 0x40D:
        D_800A9460 = 2;
        D_800A9478.unk100 = 4;
        func_80109264_ovl3();
        r = 7;
        func_8010D874_ovl3(0);
        code = 0x40D;
        break;
    case 0x40E:
        D_800A9460 = 2;
        D_800A9478.unk100 = 5;
        func_80109264_ovl3();
        r = 7;
        func_8010D874_ovl3(0);
        code = 0x40E;
        break;
    case 0x40F:
        D_800A9460 = 2;
        D_800A9478.unk100 = 6;
        func_80109264_ovl3();
        r = 7;
        func_8010D874_ovl3(0);
        code = 0x40F;
        break;
    case 0x404:
        D_800A9460 = 2;
        D_800A9478.unk100 = 1;
        func_80109264_ovl3();
        r = 7;
        func_8010D874_ovl3(0);
        code = 0x404;
        break;
    case 0x405:
        D_800A9460 = 4;
#ifdef TARGET_PC /* PC: D_800A872C, as above */
        D_800A872C = 0x70;
#else
        D_800A84F0.unk23C = 0x70;
#endif
        D_800457A6 = 4;
        code = 0x405;
        break;
    case 0x408:
        D_800A9460 = 2;
        func_80109264_ovl3();
        D_800A9478.unk100 = 3;
        n = func_800E3960_ovl1();
        func_8010D874_ovl3(0);
        if (n != 0) {
            func_80130718_ovl3();
            func_800E3DD0_ovl1();
            r = func_801326E0_ovl3(-0x61A);
        } else {
            r = 7;
            D_800A9478.unk112 = 0x10;
            D_800A9478.unk116 = 0;
            D_800A9478.unk118 = 0;
        }
        code = 0x408;
        break;
    case 0x406:
        D_800A9460 = 2;
        func_8010D874_ovl3(3);
#ifdef TARGET_PC /* PC: D_800A872C, as above */
        D_800A872C = 0x74;
#else
        D_800A84F0.unk23C = 0x74;
#endif
        func_80109264_ovl3();
        D_801581C0 = 0xF;
        code = 0x406;
        break;
    case 0x403:
        D_800A9460 = 3;
        func_80109264_ovl3();
        D_800A9478.unk100 = 7;
        D_800A9478.unk104 = 0x20;
        for (i = 0; i < 4; i++) {
            if (i != 0) {
                D_800A9478.unk128[i].unk3 = 0;
            } else {
                D_800A9478.unk128[i].unk3 = 1;
            }
        }
        r = 5;
        code = 0x403;
        break;
    case 0x407:
        D_800A9460 = 4;
        func_80109264_ovl3();
        code = 0x407;
        D_800A9478.unk100 = 0xA;
        r = func_8012EB48_ovl3(0);
        break;
    case 0x40C:
        D_800A9460 = 3;
        func_80109264_ovl3();
        D_800A9478.unk100 = 8;
        r = func_800ED0D8_ovl1();
        if (r == 0x17) {
            func_8012EC60_ovl3(0x103);
        }
        func_800173C0(0x427);
        break;
    case 0x429:
        r = func_800EEFE0_ovl1(part);
        break;
    case 0x413:
        D_800A9478.unk100 = 0xF;
        D_800A9478.unk114 = 0x10;
        D_800A9478.unk112 = 0x10;
        D_800AA050.unk34 = -1;
        func_80109264_ovl3();
        r = 7;
        break;
    case 0x416:
        func_80109264_ovl3();
        func_8012D918_ovl3();
#ifdef TARGET_PC /* PC: port_decls.h declares D_80158154 as its six bytes; this is byte 0 */
        if (D_80158154[0] != menu->unk4) {
#else
        if (D_80158154 != menu->unk4) {
#endif
            if (func_801091F0_ovl3() == 2) {
                func_8010D874_ovl3(4);
            } else {
                func_8010D874_ovl3(2);
            }
        }
#ifdef TARGET_PC /* PC: port_decls.h declares D_80158154 as its six bytes; this is byte 0 */
        D_80158154[0] = menu->unk4;
#else
        D_80158154 = menu->unk4;
#endif
        switch (func_801091F0_ovl3()) {
        case 2:
            r = 0x15;
            break;
        case 1:
        case 3:
            r = func_8012E934_ovl3();
            break;
        default:
            r = func_8012DF98_ovl3();
            break;
        }
        break;
    case 0x417:
        func_8012E2D0_ovl3(part->unk60);
        r = 5;
        D_80158155 = menu->unk4;
        break;
    case 0x41E:
        D_800A946F = part->unk60 & 0xF;
        if (func_8010B63C_ovl3(1) == 0x15) {
            MENU_BACK();
            r = 0x200;
        } else {
            switch (func_801091F0_ovl3()) {
            case 3:
                D_8015B9E0 = 0x402;
                /* fall through */
            default:
                r = 0x15;
                break;
            case 2:
                D_8015819C = menu->unk4;
                MENU_BACK();
                r = func_8013A0A4_ovl3(-0x510E);
                D_8015B9E0 = 0x402;
                break;
            }
            D_80158156 = part->unk60 & 0xF;
        }
        break;
    case 0x455:
        r = func_8013BABC_ovl3(part->unk60 & 0x7F);
        break;
    case 0x456:
        D_8015B9E0 = 0x401;
        r = func_8013BABC_ovl3(part->unk60);
        if (r == 0x464) {
            r = func_8010A2E8_ovl3();
        }
        break;
    case 0x457:
        r = func_8013BABC_ovl3(0xE);
        break;
    case 0x458:
        r = func_8013CDC0_ovl3(part->unk60);
        D_8015B9E0 = 0x402;
        break;
    case 0x459:
        r = func_8013CDC0_ovl3(5);
        break;
    case 0x41B:
        if (menu->unkA != 0) {
            r = 0x19;
        } else {
            r = func_8012E670_ovl3(-1);
        }
        break;
    case 0x41C:
        func_8012E9F0_ovl3();
        switch (func_801091F0_ovl3()) {
        case 1:
            r = func_8012DF98_ovl3();
            break;
        case 3:
            r = 5;
            break;
        case 2:
            MENU_BACK();
            func_80139B48_ovl3();
            r = 0x200;
            D_8015B9E0 = 0x402;
            break;
        }
        break;
    case 0x427:
        r = func_801394BC_ovl3(menu->unk4);
        break;
    case 0x428:
        if (func_8003D7C0(func_8000A830(0xC00, 0)) != 0) {
            D_800A9478.unk101 = 7;
            D_800A9478.unk128[0].unk0 = 0xC00;
            D_800A9478.unk128[0].unk2 = 0;
            r = func_800ED28C_ovl1();
        }
        MENU_BACK();
        break;
    case 0x41F:
        man = p[menu->unk4].unk62;
        if (!(p[menu->unk4].unk4A & 0xF) && func_8010A89C_ovl3(man, D_800A9478.unk110) == 0) {
            if (func_801091F0_ovl3() != 0xC) {
                func_8010ABD8_ovl3(D_800BD948, man, D_800A9478.unk110);
            }
            p = &p[menu->unk4];
            r = func_8010C928_ovl3();
            D_800A9478.unk110 = func_8010A908_ovl3(man);
            if (D_800A9478.unk110 < 0) {
                p->unk4A |= 4;
                n = func_8013765C_ovl3(menu->unk4, menu);
                if (n >= 0) {
                    menu->unk4 = n;
                    n = -2;
                }
                D_800A9478.unk110 = func_8010A908_ovl3(menu->unk14[menu->unk4].unk62);
            } else {
                p->unk60 &= 0xFFFC;
                p->unk60 |= D_800A9478.unk110 & 3;
                n = menu->unk4;
            }
            if (n == -1 && (r == 0x1A || r == 0x1B)) {
                if (r == D_800457A4) {
                    r = func_8010958C_ovl3(1);
                    D_80147F20 = 1;
                } else {
                    func_8010958C_ovl3(2);
                }
            }
            func_80109324_ovl3(D_80147F20);
            D_8015B9E0 = 0x402;
        } else {
            MENU_BACK();
        }
        break;
    case 0x420:
        if ((part->unk60 & 0xFF00) == 0x3200) {
            if (part->unk60 & 0x80) {
                func_801378B8_ovl3(D_800457A4);
                MENU_BACK();
                r = D_800457A4;
            } else {
                CLEAR_PICKS();
                r = func_8014194C_ovl3(0x510B);
            }
        } else if (part->unk62 == 0x8000) {
            r = func_8010C928_ovl3();
        } else {
            func_80137C28_ovl3(D_800457A4);
            MENU_BACK();
            D_8015B9E0 = 0x402;
        }
        break;
    case 0x425:
        D_8015B9E0 = 0x402;
        func_80134140_ovl3(0);
        if (D_800A9478.unk104 & 0x100000) {
            func_80135EE8_ovl3();
            r = 0x19;
        } else {
            switch (func_801091F0_ovl3()) {
            case 8:
                func_80135EE8_ovl3();
                r = 0x19;
                D_8015832C = 0;
                break;
            case 2:
                if (D_801595B2 == 2) {
                    func_80135EE8_ovl3();
                    r = 0x19;
                } else {
                    D_80158157 = 1;
#ifdef TARGET_PC /* PC: D_800AA044, D_800BD5A8 and D_800A5710, as above */
                    bcopy(D_800AA044, D_800BD5A8[D_800A5710].unkF, 0xC);
#else
                    bcopy(D_800A9FD4.unk70, D_800BD4D0.unkD8[D_800A4480.unk1290].unkF, 0xC);
#endif
                    if (func_801370A4_ovl3() == 0) {
#ifdef TARGET_PC /* PC: D_800AA044, as above */
                        if (func_80133270_ovl3(D_800AA044) == 0) {
#else
                        if (func_80133270_ovl3(D_800A9FD4.unk70) == 0) {
#endif
                            r = 0x1A;
                        } else {
                            func_800E91A0_ovl1(0x403, 0x1A);
                        }
                    } else {
                        r = func_8013B5F8_ovl3(0x1A);
                    }
                }
                break;
            case 3:
                if (func_8010B63C_ovl3(1) == 0x12) {
                    MENU_BACK();
                    r = 0x200;
                    break;
                }
            default:
                if (func_801091F0_ovl3() == 2 && D_801595B2 == 2) {
                    func_80135EE8_ovl3();
                    r = 0x19;
                } else {
                    D_80158157 = 1;
                    func_80135EE8_ovl3();
                    if (func_801370A4_ovl3() == 0) {
                        func_8010CC24_ovl3();
#ifdef TARGET_PC /* PC: D_800AA044, as above */
                        if (func_80133270_ovl3(D_800AA044) == 0) {
#else
                        if (func_80133270_ovl3(D_800A9FD4.unk70) == 0) {
#endif
                            if ((D_800A9478.unk104 & 0x10000) && D_800A9478.unk10A >= 5) {
                                r = func_8012E2F4_ovl3(0);
                            } else {
                                r = 0x1A;
                            }
                        } else {
                            func_800E91A0_ovl1(0x403, 0x1A);
                        }
                    } else {
                        r = func_8013B5F8_ovl3(0x1A);
                    }
                }
                break;
            }
        }
        break;
    case 0x45A:
        func_8013B988_ovl3(part->unk60);
        if (func_801091F0_ovl3() != 2) {
            func_8010CC24_ovl3();
        }
#ifdef TARGET_PC /* PC: D_800AA044, as above */
        if (func_80133270_ovl3(D_800AA044) != 0) {
#else
        if (func_80133270_ovl3(D_800A9FD4.unk70) != 0) {
#endif
            func_800E91A0_ovl1(0x403, 0x1A);
        } else if ((D_800A9478.unk104 & 0x10000) && D_800A9478.unk10A >= 5) {
            r = func_8012E2F4_ovl3(0);
        } else {
            r = 0x1A;
        }
        break;
    case 0x44A:
        if (D_800A9478.unk11E != 0 || D_800A9478.unk120 != 0) {
            MENU_BACK();
        } else {
            r = func_801326E0_ovl3(part->unk60);
            if (D_8015B9E0 < 0) {
                D_8015B9E0 = 0x413;
            }
        }
        break;
    case 0x44B:
    case 0x44C:
        if (D_800A9478.unk11E != 0 || D_800A9478.unk120 != 0) {
            MENU_BACK();
        } else {
            r = func_801326E0_ovl3(id);
        }
        break;
    case 0x44D:
        func_80135EE8_ovl3();
        r = 0x2A;
        break;
    case 0x44F:
        if (part->unk60 == 0x734) {
#ifdef TARGET_PC /* PC: D_800A872C, as above */
            D_800A872C = 0x69;
#else
            D_800A84F0.unk23C = 0x69;
#endif
            D_80097EC0 |= 0x8000000;
        } else {
            D_80158360[25].unk4 = 0;
            func_801353F8_ovl3(part->unk60);
            func_80135534_ovl3(0);
        }
        break;
    case 0x45E:
    case 0x45F:
        /* the same call in both else arms: this is what gives part its register */
        if (func_801091F0_ovl3() == 2) {
            if (D_801595B2 == 0) {
                r = func_80139E90_ovl3(part->unk60);
            } else {
                r = func_8013A0A4_ovl3(part->unk60 & 0xFF7F);
            }
        } else {
            r = func_8013A0A4_ovl3(part->unk60 & 0xFF7F);
        }
        break;
    case 0x460:
        D_800A9478.unk100 = 2;
#ifdef TARGET_PC /* PC: D_800BD5A8 and D_800A5710, as above */
        if (D_800BD5A8[D_800A5710].unk2 != 0) {
            part->unk74 = D_800A5710;
#else
        if (D_800BD4D0.unkD8[D_800A4480.unk1290].unk2 != 0) {
            part->unk74 = D_800A4480.unk1290;
#endif
        } else {
            part->unk74 = -1;
        }
        D_801581B4 = D_8015832C;
        func_80109264_ovl3();
        r = 7;
        D_800AA050.unk34 = -1;
        func_8010D874_ovl3(3);
        break;
    case 0x45B:
        r = func_8014194C_ovl3(0x5118);
        break;
    case 0x45C:
    case 0x45D:
        r = func_8012FABC_ovl3(id);
        break;
    case 0x461:
        r = func_8013C91C_ovl3(menu->unk4);
        break;
    case 0x464:
        CLEAR_PICKS();
        if (D_800457A4 == 0x18 && p->unk4C > 0) {
            p->unk4C = 0;
        } else {
            if (func_8010B05C_ovl3() != 0) {
                r = func_8010A19C_ovl3();
            } else {
                r = func_8010A2E8_ovl3();
            }
            D_8015B9E0 = 0x403;
        }
        break;
    case 0x462:
        n = D_800BD5A0;
        D_80158298 = -1;
        func_80135728_ovl3(0);
        func_80136784_ovl3(1);
        D_8015B9E0 = 0x402;
        D_800BD5A0 = n;
        D_800A10E4.unkD = n;
        r = 0x19;
        break;
    case 0x42D:
        if (menu->unk14[7].unk62 != 0) {
            p = &menu->unk14[menu->unk4 + 9];
            if (p->unk4A & 4) {
                p->unk4A &= ~4;
            } else {
                p->unk4A |= 4;
            }
            MENU_BACK();
            D_8015B9E0 = 0x404;
        } else {
            switch (part->unk60) {
            case 0x669:
                CLEAR_PICKS();
                r = func_8014130C_ovl3();
                break;
            case 0x66A:
                r = 0x21;
                CLEAR_PICKS();
                break;
            case 0x66B:
                r = 0x22;
                D_80158360[34].unkA = 0;
                CLEAR_PICKS();
                break;
            case 0x66C:
                r = 0x23;
                CLEAR_PICKS();
                break;
            case 0x66D:
                r = 0x24;
                CLEAR_PICKS();
                break;
            }
        }
        break;
    case 0x430:
        func_8010ABD8_ovl3(D_800BD948, D_800A9478.unk128[menu->unkA].unk0, D_80158360[38].unk14[10].unk60 & 3);
        D_800BD948++;
        func_80140D98_ovl3(2);
        break;
    case 0x42F:
        D_800A9478.unk128[menu->unkA].unk2 = D_80158360[38].unk14[10].unk60 & 3;
        r = 0x1A;
        D_8015B80C = 2;
        CLEAR_PICKS();
        break;
    case 0x42E:
        if (part->unk60 == 0x643) {
            MENU_BACK();
            r = func_8010D44C_ovl3(menu, part);
        } else if (D_8015B80C == 4) {
            MENU_BACK();
            r = 0x200;
            D_8015B9E0 = 0x402;
        } else if (part->unk62 != 0) {
            func_80140D98_ovl3(part->unk62);
        } else if (func_8014110C_ovl3() != 0) {
            func_800E91A0_ovl1(0x404, D_800A10D4);
            MENU_BACK();
            D_800A10D4 = D_800A9478.unk128[menu->unkA].unk0;
            if (func_8010B66C_ovl3(menu) == 0x1B) {
                D_800A10D4 |= 0x8000;
            }
        } else {
            MENU_BACK();
            r = 0x200;
            D_8015B9E0 = 0x402;
        }
        break;
    case 0x431:
        CLEAR_PICKS();
        r = func_8014194C_ovl3(p[menu->unk4].unk60);
        break;
    case 0x432:
        if (part->unk60 != 0x643) {
            if (menu->unk14[8].unk62 != 0) {
                D_80158360[32].unk4 = 8;
                menu->unk14[8].unk78 = D_80104D08[0] | (D_80104D08[1] << 8);
                menu->unk14[8].unk7A = D_80104D08[2] | (D_80104D08[3] << 8);
                func_80133478_ovl3(0x20);
            } else {
                func_801416A0_ovl3();
            }
            D_8015B9E0 = 0x413;
        }
        MENU_BACK();
        r = 0x200;
        break;
    case 0x437:
        func_80142780_ovl3(p[menu->unk4].unk60 & 0xFF);
        break;
    case 0x438:
        D_801056E0 = -0x14 - (menu->unk14[menu->unk4].unk60 & 0xFF);
        if (func_80142B48_ovl3() == 0) {
            if (menu->unk14[10].unk62 & 0xFF) {
                func_80142780_ovl3(-1);
                D_8015B9E0 = 0x413;
            } else {
                func_801430DC_ovl3(2);
                MENU_BACK();
                r = 0x200;
                D_8015B9E0 = 0x413;
            }
        } else {
            MENU_BACK();
        }
        break;
    case 0x439:
        func_801430DC_ovl3(1);
        MENU_BACK();
        MENU_BACK();
        r = 0x200;
        D_8015B9E0 = 0x413;
        break;
    case 0x43A:
        if (part->unk62 == 0 && part->unk60 != 0x643) {
            D_801056E0 = CLEAR_PICKS();
        }
        MENU_BACK();
        r = 0x200;
        D_8015B9E0 = 0x413;
        break;
    case 0x43B:
    case 0x43C:
    case 0x43D:
        r = func_80143698_ovl3(id);
        break;
    case 0x43E:
        p[8].unk4D = 1;
        p[8].unk78 = p[8].unk62;
        p[8].unk7A = p[8].unk74 + p[8].unk4C;
        MENU_BACK();
        r = 0x200;
        D_8015B9E0 = 0x402;
        break;
    case 0x43F:
        if (part->unk60 != 0x643) {
            func_8014365C_ovl3();
            D_8015B9E0 = 0x413;
        }
        MENU_BACK();
        r = 0x200;
        break;
    case 0x441:
        func_801445CC_ovl3(0x441);
        MENU_BACK();
        break;
    case 0x440:
        if (p[23].unk62 == 2) {
            p[23].unk62 += p[23].unk4C;
            r = func_80144A38_ovl3(p[23].unk4C);
        } else {
            p[23].unk4C = -1;
            D_80158360[35].unk4 = 0x15;
            D_8015B9E0 = 0x401;
            MENU_BACK();
        }
        break;
    case 0x442:
    case 0x443:
    case 0x444:
        func_801445CC_ovl3(id);
        break;
    case 0x446:
        r = func_80144BB8_ovl3();
        if (r == D_800457A4) {
            MENU_BACK();
        }
        break;
    case 0x400:
        func_80017C64(0, 0, 0x50);
        D_80158150 = 0;
        func_800E2E88_ovl1();
        D_8015832C = 0;
        func_80109264_ovl3();
        func_8012D2EC_ovl3(2);
        D_8015832C = 0;
        func_800E91A0_ovl1(func_800E53C8_ovl1(0) == 0x40 ? 0x401 : 0x402, 1);
        D_8015B9E0 = 0x417;
        break;
    }
    switch (code) {
    case 0x402:
        D_8015B9E0 = 0x421;
        break;
    case 0x404:
        D_8015B9E0 = 0x42B;
        break;
    case 0x406:
        D_8015B9E0 = 0x422;
        break;
    case 0x408:
        D_8015B9E0 = 0x42C;
        break;
    case 0x40D:
        D_8015B9E0 = 0x423;
        break;
    case 0x40E:
        D_8015B9E0 = 0x424;
        break;
    case 0x40F:
        D_8015B9E0 = 0x425;
        break;
    case 0x403:
        D_8015B9E0 = 0x426;
        break;
    case 0x40C:
        D_8015B9E0 = 0x427;
        break;
    case 0x405:
        D_8015B9E0 = 0x428;
        break;
    case 0x407:
        D_8015B9E0 = 0x429;
        break;
    case 0x40B:
        D_8015B9E0 = 0x42A;
        break;
    }
    return r;
}
