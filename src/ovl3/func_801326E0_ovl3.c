#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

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

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} Res;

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
extern Unk800A84F0 D_800A84F0;
extern Bracket D_800A10E4;
extern Menu D_80158F90;
extern s32 D_8015B9E0;

extern s16 D_800457A4;
extern s32 D_80091C88;
extern s32 D_80097EC0;
extern s32 D_80097EC8;
extern u8 D_800A946F;
extern s32 D_800AA084;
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
        } else if (D_800A84F0.unk8[D_800A10E4.unk30].unk2 != 0) {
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
            D_80097EC0 &= ~0x8000000;
            func_80135EE8_ovl3();
            r = 0x19;
            D_8015B9E0 = 0x402;
        }
        break;
    case 0x625:
        if (D_800A10E4.unk14 == 0 && m->unk14->unk4C != func_80130124_ovl3(D_800A10E4.unk30)) {
            m->unk14->unk4C = func_80130124_ovl3(D_800A10E4.unk30);
        } else if (D_800A84F0.unk8[D_800A10E4.unk30].unk2 == 0) {
            func_801337A8_ovl3(0);
            func_80135728_ovl3(0);
            func_80136784_ovl3(1);
            if (func_8013843C_ovl3() == 0) {
                D_80158344 = func_80138360_ovl3();
                r = D_800457A4;
            } else {
                r = 0x19;
                D_80097EC0 |= 0x8000000;
            }
            D_8015B9E0 = 0x402;
        }
        if (D_800A84F0.unk8[D_800A10E4.unk30].unk2 != 0) {
            D_8015B9E0 = 0x403;
        }
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        break;
    }
    return r;
}
