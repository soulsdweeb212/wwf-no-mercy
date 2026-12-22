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
    s16 unk52;
    s16 unk54;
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
    u8 pad78[0x10];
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
    u8 unk0;
    u8 pad1[0x15];
    u8 unk16[0x16];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[2];
    u16 unk30;
    u16 unk32;
    u8 unk34;
    u8 unk35;
} Career;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 padE[0x10];
    u8 unk1E;
    u8 pad1F[3];
} Team;

typedef struct {
    u8 pad0[0xD1];
    s8 unkD1;
    u8 padD2[6];
    Team unkD8[15];
} S800BD4D0;

typedef struct {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

void func_80139C28_ovl3(s32);
s32 func_801391B0_ovl3(s32);
void func_8012EC60_ovl3(s32);
s32 func_8014194C_ovl3(s32);
s32 func_8012E934_ovl3(void);
void func_80139B48_ovl3(void);
void func_800E4218_ovl1(Career *);
void func_800E430C_ovl1(Career *);
void func_800E91A0_ovl1(s32, s32);
s32 func_8013B24C_ovl3(s32, s32, s32, s32, s32);
void func_80139608_ovl3(void);
s32 func_80139E1C_ovl3(void);
s32 func_8013AA48_ovl3(s32);
void func_80136CC8_ovl3(s32);
s32 func_8013843C_ovl3(void);
s32 func_80138360_ovl3(void);
void func_80139554_ovl3(s32);
#ifdef TARGET_PC
/* PC: D_800AA088, the current career, is the s8 at +0x38 of overlay 4's D_800AA050 (a name inside another object). */
typedef struct {
    u8 pad0[0x38];
    s8 unk38; /* N64 +0x38 */
} S800AA050;
extern S800AA050 D_800AA050;
#define D_800AA088 D_800AA050.unk38
#else
extern s8 D_800AA088; /* D_800AA050 + 0x38, the current career */
#endif
#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own, and its s32 at +0x23C is D_800A872C. */
extern s32 D_800A872C;
#else
extern S800A84F0 D_800A84F0;
#endif
#ifdef TARGET_PC
/* PC: the fields of D_800BD4D0 that this file uses lie behind its 0xD0 bytes: D_800BD5A1 (+0xD1), D_800BD5A8 (+0xD8, the 15 teams) are variables of its own. */
extern s8 D_800BD5A1;
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern S800A5FB8 D_800A5FB8;
extern Career D_80158170[];
#ifdef TARGET_PC
/* PC: D_801595A8, D_8015A1D8 are places inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#define D_8015A1D8 (D_80158360[25])
#else
extern Menu D_801595A8;
extern Menu D_8015A1D8;
#endif
extern u16 D_8015039C[][6];
extern s8 D_80156C48[];
extern s8 D_800A5710;
extern s16 D_8015832C;
extern s16 D_800457A4;
extern s16 D_801581C0;
extern s32 D_8015B9E0;
#ifdef TARGET_PC
/* PC: D_8015B824 is the fourth number of D_8015B818, one object of four s32. */
extern s32 D_8015B818[4];
#define D_8015B824 D_8015B818[3]
#else
extern s32 D_8015B824;
#endif
extern s32 D_80097EC0;

/* the career menu: what the chosen item does; returns the next screen */
s32 func_8013A0A4_ovl3(s32 arg0) {
    Menu *m = &D_801595A8;
    Part *p = D_801595A8.unk14;
    Part *cur = &p[D_801595A8.unk4];
    Part *q = &p[6];
    s32 r = 0xF;
    s32 count;
    s32 i;

    switch (arg0) {
    case 0x510D:
        r = func_8014194C_ovl3(0x510D);
        D_8015B9E0 = 0x402;
        break;
    case 0x510F:
        r = func_8014194C_ovl3(0x510F);
        D_8015B9E0 = 0x402;
        break;
    case 0x510E:
        r = 5;
        D_8015B9E0 = 0x402;
        break;
    case 0x5110:
        r = func_8012E934_ovl3();
        D_8015B9E0 = 0x402;
        break;
    case 0x5111:
        D_8015B824 = D_80158170[D_800AA088].unk32;
        r = func_8014194C_ovl3(0x5111);
        D_8015B9E0 = 0x402;
        break;
    case 0x5113:
#ifdef TARGET_PC
        /* PC: the N64 tests the address of the text at +0x16, which is never 0, so it always takes +0x30. */
        D_8015B824 = D_80158170[D_800AA088].unk30;
#else
        D_8015B824 = D_80158170[D_800AA088].unk16 ? D_80158170[D_800AA088].unk30 : 1;
#endif
        r = func_8014194C_ovl3(0x5113);
        D_8015B9E0 = 0x402;
        break;
    case 0x5112:
        if (D_80158170[D_800AA088].unk34 == 0xFF) {
            D_8015B824 = 0x60;
        } else {
            D_8015B824 = D_80158170[D_800AA088].unk34;
        }
        r = func_8014194C_ovl3(0x5112);
        D_8015B9E0 = 0x402;
        break;
    case -0x510E:
        D_80158170[D_800AA088].unk30 = D_8015039C[D_80158170[D_800AA088].unk2C][0];
        func_80139B48_ovl3();
        r = 0x200;
        break;
    case 0x642:
        func_80139C28_ovl3(1);
        p[6].unk4A &= 0xFFF0;
        p[6].unk40 = p[6].unk64->unk0;
        p[6].unk44 = p[6].unk64->unk2;
        p[6].unk4A &= 0xFFF7;
        D_801595A8.unk4 = 6;
        D_801595A8.unkA = 1;
        func_801391B0_ovl3(-1);
        count = 0;
        for (i = 0; i < D_80158170[D_800AA088].unk2D; i++) {
            count += D_80156C48[i] != 0;
        }
        if (count >= D_80158170[D_800AA088].unk2D) {
            func_8012EC60_ovl3(0x505);
        } else {
            func_8012EC60_ovl3(0x104);
        }
        D_800A5710 = 0;
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        D_8015B9E0 = 0x402;
        break;
    case 0x622:
        func_800E4218_ovl1(&D_80158170[D_800AA088]);
        r = func_8013B24C_ovl3(1, 3, 0xF, 0, r);
        D_8015832C = 0;
        D_8015B9E0 = 0x413;
        break;
    case 0x61A:
        p[6].unk4A &= 0xFFF7;
        func_80139608_ovl3();
        D_8015832C = 0;
        D_8015B9E0 = 0x402;
        break;
    case 0x633:
        D_801581C0 = 0;
        func_800E91A0_ovl1(0x407, 0);
        break;
    case 0x619:
        for (i = 0; i < 15; i++) {
#ifdef TARGET_PC
            /* PC: the fields behind D_800BD4D0's 0xD0 bytes are variables of their own (see above). */
            D_800BD5A8[i].unk1E = 0;
#else
            D_800BD4D0.unkD8[i].unk1E = 0;
#endif
        }
        func_800E4218_ovl1(&D_80158170[D_800AA088]);
        r = func_8013B24C_ovl3(1, 3, 0xF, 0, r);
        D_8015832C = 0;
        D_8015B9E0 = 0x413;
        break;
    case 0x641:
        r = func_8013B24C_ovl3(3, 4, 2, func_80139E1C_ovl3(), r);
        D_8015832C = 0;
        D_8015B9E0 = 0x402;
        break;
    case 0x643:
        switch (D_801595A8.unkA) {
        case 1:
            func_80139C28_ovl3(0);
            D_801595A8.unkA = 0;
            p[6].unk4A |= 2;
            func_8012EC60_ovl3(0x506);
            D_801595A8.unk4 = 0;
            break;
        case 0:
        default:
            r = D_800457A4;
            D_801581C0 = 2;
#ifdef TARGET_PC
            /* PC: the rows are D_800A84F8 (see above). */
            D_800A872C = 0x74;
#else
            D_800A84F0.unk23C = 0x74;
#endif
            break;
        }
        D_8015B9E0 = 0x403;
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        break;
    case 0x6800:
    case 0x6801:
    case 0x6802:
        D_800AA088 = cur->unk60;
        func_800E430C_ovl1(&D_80158170[D_800AA088]);
        if (D_80158170[D_800AA088].unk0 != 0) {
            m->unkA = 2;
#ifdef TARGET_PC
            /* PC: as above. */
            func_8012EC60_ovl3(D_800BD5A8[func_801391B0_ovl3(-2)].unk1E != 0 ? 0x102 : 0x101);
#else
            func_8012EC60_ovl3(D_800BD4D0.unkD8[func_801391B0_ovl3(-2)].unk1E != 0 ? 0x102 : 0x101);
#endif
            q->unk4C = -1;
            D_800A5710 = -1;
            q->unk56 = 0xFF;
            D_8015B9E0 = 0x401;
            q->unk4A &= 0xFFF0;
            D_801595A8.unk4 = 9;
        } else {
            func_80139C28_ovl3(0);
            func_8012EC60_ovl3(0x104);
            D_801595A8.unk4 = 0;
        }
        D_8015B9E0 = 0x402;
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        break;
    case 0x623:
    case 0x624:
#ifdef TARGET_PC
        /* PC: as above. */
        r = func_8013AA48_ovl3(D_800BD5A1);
#else
        r = func_8013AA48_ovl3(D_800BD4D0.unkD1);
#endif
        D_8015B9E0 = 0x402;
        break;
    case 0x625:
#ifdef TARGET_PC
        /* PC: as above. */
        r = func_8013AA48_ovl3(D_800BD5A1);
#else
        r = func_8013AA48_ovl3(D_800BD4D0.unkD1);
#endif
        func_80136CC8_ovl3(0);
        if (func_8013843C_ovl3() == 0) {
            func_80139554_ovl3(func_80138360_ovl3());
            func_800E4218_ovl1(&D_80158170[D_800AA088]);
            r = func_8013B24C_ovl3(0, 9, D_800457A4, 0, 0xF);
            func_80139608_ovl3();
            D_8015832C = 0;
        } else {
            r = 0x19;
            D_800A5FB8.unk70[0] = D_800A5FB8.unk70[1] = D_800A5FB8.unk70[2] = D_800A5FB8.unk70[3] = 0;
            D_8015A1D8.unk4 = 0;
            D_80097EC0 |= 0x8000000;
        }
        D_8015B9E0 = 0x402;
        break;
    }
    return r;
}
