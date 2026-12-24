#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
    u8 pad10[2];
    s16 unk12;
    u16 unk14;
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
    u8 pad7C[0xC];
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
    u8 pad0[0x104];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} Game;

#ifdef TARGET_PC
/* PC: the rows are port_decls.h's SaveEntry (D_800A84F8). */
typedef SaveEntry Res;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[0x46];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Bracket;

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Unk800A84F0 D_800A84F0;
#endif
extern Bracket D_800A10E4;
#ifdef TARGET_PC
/* PC: D_80158F90 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F90 (D_80158360[10])
#else
extern Menu D_80158F90;
#endif
extern s32 D_8015B9E0;

extern s16 D_800457A4;
extern s32 D_80091C88;
#ifdef TARGET_PC
/* PC: D_80097EC0 is port_decls.h's RunRecord (its flags at +0x00; D_80097EC8 is its +0x08); D_800A946F is
 * D_800A946E[1]; D_800AA084 is the s32 at +0x34 of overlay 4's D_800AA050 (names inside other objects). */
extern RunRecord D_80097EC0;
#define D_80097EC8 D_80097EC0.unk8
extern u8 D_800A946E[3];
#define D_800A946F D_800A946E[1]
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_80097EC0;
extern s32 D_80097EC8;
extern u8 D_800A946F;
extern s32 D_800AA084;
#endif
extern s32 D_801581F0[4];
extern s16 D_8015832C;
extern s32 D_80158344;
extern s32 D_8015B818[2];

void func_800E3E64_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_8012EC60_ovl3(s32);
s32 func_8012EE3C_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130124_ovl3 */
s32 func_80130124_ovl3(s32);
#endif
s32 func_80130888_ovl3(void);
s32 func_801320B0_ovl3(s32);
#ifdef TARGET_PC
/* PC: the definition's type (src/ovl3/func_80132430_ovl3.c): two parameters. */
void func_80132430_ovl3(s32 mode, s32 value);
#else
void func_80132430_ovl3(s32);
#endif
s32 func_801324E8_ovl3(s32, s32);
void func_80132628_ovl3(void);
void func_801337A8_ovl3(s32);
void func_80135728_ovl3(s32);
void func_80135EE8_ovl3(void);
s32 func_80136784_ovl3(s32);
s32 func_80138360_ovl3(void);
s32 func_8013843C_ovl3(void);

/* func_801326E0_ovl3 - name: actOnMatchSidesCode(code)
 *
 * Carries out a code of the menu D_80158F90 (0x44B and -0x44B pick and drop a slot, 0x619 to 0x625 and 0x642 to 0x648
 * set the count, start the match or go back, inferred) and returns the screen to go to, or -1.
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 *   menu    one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *           cursor is on, +0x14 the address of its entries.
 *
 * Worth knowing:
 *   - For 0x642 it calls func_80132430_ovl3(0) with one argument; the definition takes two and reads the second only
 *     after it has set it (mode 0).
 *   - The N64 code names D_80091C88 as D_80091C84 + 4 (asm); this file uses D_80091C88.
 */
s32 func_801326E0_ovl3(s32 arg0) {
    Menu *m = &D_80158F90;
    s32 r = -1;
    s32 kind = func_801091F0_ovl3();
    s32 i;
    s32 n;
    s32 cur;

    switch (arg0) {
    case 0x44B:
        if (D_801581F0[0] < 0) {
            D_801581F0[0] = m->unk4 - 1;
            func_801324E8_ovl3(0, D_801581F0[0]);
            for (i = 0; i < 3; i++) {
                if (!(m->unk14[20 + i].unk4A & 0xB)) {
                    m->unk14[20 + i].unk4A |= 4;
                }
            }
            func_801320B0_ovl3(0x400);
        } else {
            D_8015B818[0] = m->unk4 - 1;
            func_801324E8_ovl3(1, D_8015B818[0]);
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            if (D_8015832C > 0) {
                D_8015832C--;
            }
        }
        r = 10;
        break;
    case -0x44B:
        cur = func_801324E8_ovl3(-1, D_801581F0[0]);
        D_800A9478.unk116 = cur;
        if (D_800A10E4.unk14 == 1) {
            D_80158F90.unk4 = cur + 1;
        }
        D_801581F0[0] = -1;
        for (i = 0; i < 3; i++) {
            if (!(m->unk14[20 + i].unk4A & 0xB)) {
                m->unk14[20 + i].unk4A &= ~4;
            }
        }
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        r = 10;
        D_8015B9E0 = 0x403;
        break;
    case -0x61A:
        r = func_80130888_ovl3();
        D_800A9478.unk116 = D_800A9478.unk118 = 16;
        func_8012EC60_ovl3(0x81);
        D_80158F90.unk4 = 0x14;
        D_800A10E4.unk30 = -1;
        break;
    case 0x61A:
        D_8015832C = 0;
        r = func_80130888_ovl3();
        D_8015B9E0 = 0x413;
        break;
    case 0x619:
        if (D_800A10E4.unk14 == 1) {
            D_800A9478.unk112 = 12;
        } else {
            D_800A9478.unk112 = 16;
        }
        r = 7;
        D_800A9478.unk116 = D_800A9478.unk118 = 0;
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        D_8015B9E0 = 0x413;
        break;
    case 0x648:
    case 0x649:
        if (arg0 == 0x648) {
            n = (D_800A9478.unk104 & 2) ? 4 : 1;
        } else {
            n = (D_800A9478.unk104 & 2) ? 2 : 0;
        }
        for (i = 0; i < 16; i++) {
            m->unk14[1 + i].unk4C = n;
        }
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        r = 10;
        D_8015B9E0 = 0x404;
        break;
    case 0x642:
        D_80091C88 = D_800A946F;
        D_80097EC8 = D_800AA084;
#ifdef TARGET_PC
        /* PC: the N64 call leaves a1 as it was (asm: no write of a1 before the jal at 0x80132A98). For a mode of 0,
         * func_80132430_ovl3 sets value from each entry before it reads it, so 0 stands for that register here. */
        func_80132430_ovl3(0, 0);
#else
        func_80132430_ovl3(0);
#endif
        r = func_80130888_ovl3();
        D_8015832C = 0;
        func_800E3E64_ovl1();
        func_80132628_ovl3();
        D_8015B9E0 = 0x401;
        break;
    case -0x44A:
        if (kind == 0xE) {
            if (D_80158F90.unk14->unk62 != 0) {
                D_80158F90.unk14->unk62 = 0;
                D_80158F90.unk14[20].unk4A &= ~0xC;
                D_80158F90.unk14[22].unk4A |= 0xC;
                D_80158F90.unk4 = 0x14;
                r = 10;
                D_8015B9E0 = 0x403;
            } else {
                r = 0x200;
            }
        } else {
            r = 0x200;
        }
        break;
    case 0x44C:
    case 0x623:
    case 0x624:
        if (kind == 0xE && m->unk14->unk4C != func_80130124_ovl3(D_800A10E4.unk30)) {
            m->unk14->unk4C = func_80130124_ovl3(D_800A10E4.unk30);
            if (D_8015832C > 0) {
                D_8015832C--;
            }
#ifdef TARGET_PC
        /* PC: the rows are D_800A84F8 (see above). */
        } else if (D_800A84F8[D_800A10E4.unk30].unk2 != 0) {
#else
        } else if (D_800A84F0.unk8[D_800A10E4.unk30].unk2 != 0) {
#endif
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            D_8015B9E0 = 0x403;
        } else if (kind == 0xF) {
            func_80135EE8_ovl3();
            r = func_8012EE3C_ovl3();
        } else {
            func_801337A8_ovl3(0);
            func_80135728_ovl3(1);
#ifdef TARGET_PC
            /* PC: the game mode's flags are RunRecord's unk0 (see above). */
            D_80097EC0.unk0 &= ~0x8000000;
#else
            D_80097EC0 &= ~0x8000000;
#endif
            func_80135EE8_ovl3();
            r = 0x19;
            D_8015B9E0 = 0x402;
        }
        break;
    case 0x625:
        if (D_800A10E4.unk14 == 0 && m->unk14->unk4C != func_80130124_ovl3(D_800A10E4.unk30)) {
            m->unk14->unk4C = func_80130124_ovl3(D_800A10E4.unk30);
#ifdef TARGET_PC
        /* PC: as above. */
        } else if (D_800A84F8[D_800A10E4.unk30].unk2 == 0) {
#else
        } else if (D_800A84F0.unk8[D_800A10E4.unk30].unk2 == 0) {
#endif
            func_801337A8_ovl3(0);
            func_80135728_ovl3(0);
            func_80136784_ovl3(1);
            if (func_8013843C_ovl3() == 0) {
                D_80158344 = func_80138360_ovl3();
                r = D_800457A4;
            } else {
                r = 0x19;
#ifdef TARGET_PC
                /* PC: as above. */
                D_80097EC0.unk0 |= 0x8000000;
#else
                D_80097EC0 |= 0x8000000;
#endif
            }
            D_8015B9E0 = 0x402;
        }
#ifdef TARGET_PC
        /* PC: as above. */
        if (D_800A84F8[D_800A10E4.unk30].unk2 != 0) {
#else
        if (D_800A84F0.unk8[D_800A10E4.unk30].unk2 != 0) {
#endif
            D_8015B9E0 = 0x403;
        }
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        break;
    }
    return r;
}
