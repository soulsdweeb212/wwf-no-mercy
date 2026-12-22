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
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[8];
} Career;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

void func_80139C28_ovl3(s32);
s32 func_801391B0_ovl3(s32);
void func_8012EC60_ovl3(s32);
s32 func_8014194C_ovl3(s32);
s32 func_8012E934_ovl3(void);
extern S800AA050 D_800AA050;
#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own, and its s32 at +0x23C is D_800A872C. */
extern s32 D_800A872C;
#else
extern S800A84F0 D_800A84F0;
#endif
extern Career D_80158170[];
#ifdef TARGET_PC
/* PC: D_801595A8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#else
extern Menu D_801595A8;
#endif
extern s8 D_80156C48[];
extern s8 D_800A5710;
extern s16 D_8015832C;
extern s16 D_800457A4;
extern s16 D_801581C0;
extern s32 D_8015B9E0;

s32 func_80139E90_ovl3(s32 arg0) {
    Part *p = D_801595A8.unk14;
    s32 r = 0xF;
    s32 count;
    s32 i;
    s32 id;

    switch (arg0) {
    case 0x8800:
        r = func_8014194C_ovl3(0x510D);
        D_8015B9E0 = 0x402;
        break;
    case 0x8802:
        r = func_8014194C_ovl3(0x510F);
        D_8015B9E0 = 0x402;
        break;
    case 0x8801:
        r = 5;
        D_8015B9E0 = 0x402;
        break;
    case 0x8803:
        r = func_8012E934_ovl3();
        D_8015B9E0 = 0x402;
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
        for (i = 0; i < D_80158170[D_800AA050.unk38].unk2D; i++) {
            count += D_80156C48[i] != 0;
        }
        if (count >= D_80158170[D_800AA050.unk38].unk2D) {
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
    case 0x643:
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
    return r;
}
