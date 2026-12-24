#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry, MenuEntryDef and MenuScreen; D_801595B2 is +0xA of screen 15 of
 * D_80158360, D_80158155 and D_80158157 bytes of D_80158154 (docs/port.md, "Names inside other objects"). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#define D_801595B2 (D_80158360[15].unkA)
#define D_80158155 (D_80158154[1])
#define D_80158157 (D_80158154[3])
#else
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
} ItemDef;

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[2];
    ItemDef *unk64;
    u8 pad68[0x20];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    u16 unk108;
    s16 unk10A;
    u8 pad10C[0x12];
    s16 unk11E;
    s16 unk120;
} Game;

typedef struct {
    u8 pad0[0x70];
    u8 unk70[0xC];
} S800A9FD4;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
} S8009ED0C;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} S800A93C8;

extern s16 D_800457A4;
#ifdef TARGET_PC
/* PC: D_8009ED0C + 0xC, D_800A84F0 + 0x23C and D_800A93C8 + 0x50 are the variables D_8009ED18, D_800A872C and
 * D_800A9418 (as func_800E91A0_ovl1). */
extern s32 D_8009ED18;
extern s32 D_800A872C;
extern s32 D_800A9418;
#else
extern S8009ED0C D_8009ED0C;
extern S800A84F0 D_800A84F0;
extern S800A93C8 D_800A93C8;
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
#ifdef TARGET_PC /* PC: D_8010663C is +0x4 of overlay 1's PadRecord D_80106638 (port_decls.h) */
#define D_8010663C (D_80106638.held)
#else
extern u16 D_8010663C;
#endif
extern s32 D_80158150;
extern s8 D_80158154[6];
#ifndef TARGET_PC /* on PC, a place inside another object (above) */
extern s8 D_80158155;
extern s8 D_80158157;
#endif
extern s16 D_8015832C;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360; a place inside another object (above) */
extern Menu D_80158360[];
extern u16 D_801595B2;
#endif
extern s32 D_8015B9E0;

void func_80017C64(s32, s16, s8);
void func_800E91A0_ovl1(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_80109264_ovl3(void);
void func_8010B5D4_ovl3(s32, s32);
s32 func_8010B63C_ovl3(s32);
void func_8010CC24_ovl3(void);
void func_8010D874_ovl3(s32);
s32 func_8010DAF8_ovl3(Menu *, s32, Part *);
void func_8012D918_ovl3(void);
void func_8012E2D0_ovl3(s32);
s32 func_8012E2F4_ovl3(s32);
s32 func_8012E9F0_ovl3(void);
s32 func_801326E0_ovl3(s32);
s32 func_80133270_ovl3(u8 *);
void func_80133DF8_ovl3(void);
void func_80134140_ovl3(s32);
void func_801353F8_ovl3(s32);
void func_80135534_ovl3(s32);
void func_80135EE8_ovl3(void);
s32 func_8013A0A4_ovl3(s32);
s32 func_8013B988_ovl3(s32);

/* func_8010CE74_ovl3 - name: chooseEntry(screen, code)
 *
 * What pressing A or Start on the chosen entry of screen does, screen by screen: most screens run the entry's code
 * (func_8010DAF8_ovl3) and push the screen on the back stack (func_8010B5D4_ovl3); the settings screens take the
 * chosen value (match kind, ring, rules ...) and go on to the wrestler list 0x1A or to the next step; screen 0 also
 * stops the music. Returns the screen to show.
 *
 * Terms:
 *   back stack  D_80158218, up to 0x40 halfwords (a screen in the low byte, its chosen entry in the high byte),
 *               D_8015832C the number on it; func_8010B5D4_ovl3 pushes, func_8010B66C_ovl3 pops.
 *   screen      one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *               shown.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 */
s32 func_8010CE74_ovl3(Menu *menu, s32 arg1) {
    Part *part = &menu->unk14[menu->unk4];
    s32 r = D_800457A4;

    switch (D_800457A4) {
    case 2:
    case 3:
    case 4:
        r = func_8010DAF8_ovl3(menu, part->unk64->unk12, part);
        func_8010B5D4_ovl3(D_800457A4, menu->unk4);
        break;
    case 10:
        if (arg1 == 0x44A) {
            if (D_800A9478.unk11E != 0 || D_800A9478.unk120 != 0) {
                if (D_8015832C > 0) {
                    D_8015832C--;
                }
            } else {
                r = func_801326E0_ovl3(part->unk60);
                switch (part->unk60) {
                case 0x623:
                case 0x624:
                    func_8010B5D4_ovl3(D_800457A4, menu->unk4);
                    break;
                }
                if (D_8015B9E0 < 0) {
                    D_8015B9E0 = 0x413;
                }
            }
        }
        break;
    case 15:
        switch (menu->unk4) {
        case 9:
        case 10:
        case 11:
            r = func_8013A0A4_ovl3(part->unk60 & 0xFF7F);
            break;
        case 6:
            func_8010B5D4_ovl3(D_800457A4, 6);
            r = func_8010DAF8_ovl3(menu, part->unk64->unk12, part);
            break;
        default:
            menu->unk4 = 9;
            break;
        }
        break;
    case 0:
        func_80017C64(0, 0, 0x50);
        D_80158150 = 0;
        if (D_8010663C & 0x2000) {
#ifdef TARGET_PC /* PC: variables of their own, as above */
            D_800A872C = 0x50;
            D_8009ED18 = 0;
            D_800A9418 = 1;
#else
            D_800A84F0.unk23C = 0x50;
            D_8009ED0C.unkC = 0;
            D_800A93C8.unk50 = 1;
#endif
            break;
        }
    case 1:
        r = func_8010DAF8_ovl3(menu, part->unk64->unk12, part);
        break;
    case 25:
        if (part->unk64->unk12 == 0x44F) {
            D_80158360[25].unk4 = 0;
            func_801353F8_ovl3(part->unk60);
            func_80135534_ovl3(0);
        } else {
            func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            r = 0x2A;
            func_80135EE8_ovl3();
        }
        break;
    case 28:
    case 29:
        r = func_8010DAF8_ovl3(menu, part->unk64->unk12, part);
        func_8010B5D4_ovl3(D_800457A4, menu->unk4);
        break;
    case 5:
    case 6:
    case 7:
    case 9:
    case 12:
    case 21:
        switch (func_801091F0_ovl3()) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
            switch (D_800457A4) {
            case 7:
                func_80109264_ovl3();
                func_8012D918_ovl3();
                if (D_80158154[0] != menu->unk4) {
                    func_8010D874_ovl3(2);
                }
                D_80158154[0] = menu->unk4;
                break;
            case 5:
                D_800A946F = part->unk60 & 0xF;
                break;
            case 6:
                func_8012E2D0_ovl3(part->unk60);
                D_80158155 = menu->unk4;
                break;
            case 9:
                func_8012E9F0_ovl3();
                break;
            case 21:
                if (func_801091F0_ovl3() == 3 && func_8010B63C_ovl3(0) == 0x12) {
                    return 0x200;
                }
                func_80134140_ovl3(0);
                D_80158157 = 1;
                break;
            case 12:
                func_8013B988_ovl3(part->unk60);
                break;
            }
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
            func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            break;
        case 7:
            if (D_800457A4 == 5) {
                D_800A946F = part->unk60 & 0xF;
            }
            func_80133DF8_ovl3();
            r = 0x1A;
            func_80135EE8_ovl3();
            func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            break;
        case 2:
            if (D_801595B2 == 2) {
                r = 0x19;
                func_80135EE8_ovl3();
                func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            } else if (D_800457A4 != 5 && D_800457A4 != 9) {
                switch (D_800457A4) {
                case 12:
                    func_8013B988_ovl3(part->unk60);
                    break;
                case 7:
                    func_8012D918_ovl3();
                    if (D_80158154[0] != menu->unk4) {
                        func_8010D874_ovl3(3);
                    }
                    D_80158154[0] = menu->unk4;
                    break;
                }
                func_80134140_ovl3(1);
#ifdef TARGET_PC /* PC: D_800AA044, as above */
                if (func_80133270_ovl3(D_800AA044) == 0) {
#else
                if (func_80133270_ovl3(D_800A9FD4.unk70) == 0) {
#endif
                    func_80135EE8_ovl3();
                    r = 0x1A;
                } else {
                    func_800E91A0_ovl1(0x403, 0x1A);
                }
                func_8010B5D4_ovl3(D_800457A4, menu->unk4);
            }
            break;
        }
        break;
    }
    return r;
}
