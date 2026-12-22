#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3, D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie
 * where overlay 2 has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u8 unk6[4];
    u8 padA[4];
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
    u8 pad3[9];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[50];
} Game;

void func_801405C8_ovl3(s32, s32, s32, s32);
s32 func_80140590_ovl3(void);
void func_80140950_ovl3(s32);
void func_801409E0_ovl3(s32, s32, s32);
void func_801420F0_ovl3(void);
void func_8010ABD8_ovl3(s32, s32, s32);
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: D_8015A928 and D_8015B1B0 are no variables of their own: screens 31 and 38 of D_80158360. */
#define D_8015A928 (D_80158360[31])
#define D_8015B1B0 (D_80158360[38])
#else
extern Menu D_8015A928;
extern Menu D_8015B1B0;
#endif
extern Game D_800A9478;
extern s32 D_800BD948; /* D_800BD930 + 0x18 */
extern s16 D_8015832C;
extern s32 D_8015B80C;
extern s32 D_8015B9E0;

s32 func_80140D98_ovl3(s32 arg0) {
    Part *p = D_8015A928.unk14;
    s32 n;
    s32 i;
    s32 bits;

    switch (arg0) {
        case 0:
        case 2:
            for (i = 0; i < 5; i++) {
                p[i].unk44 = p[i + 9].unk44;
                func_8012D2A0_ovl3(&p[i], 0, 0x10, 0xE0);
                p[i + 9].unk4A &= 0xFFF0;
                if (i >= 2 && func_80140590_ovl3() != 0) {
                    p[i].unk4A |= 4;
                    p[i + 9].unk4A |= 4;
                } else {
                    p[i + 9].unk4A &= ~4;
                }
            }
            p[5].unk4A |= 1;
            p[6].unk4A |= 1;
            p[7].unk62 = arg0 + 1;
            D_8015A928.unk4 = 7;
            n = D_800A9478.unk128[D_800BD948 - 1].unk2;
            if (arg0 == 2) {
                n |= 4;
            }
            func_80140950_ovl3(0);
            func_801409E0_ovl3(1, D_800A9478.unk128[D_800BD948 - 1].unk0, n);
            break;
        case -2:
            D_800BD948--;
            func_8010ABD8_ovl3(D_800BD948, -1, -1);
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            D_8015B80C = 1;
            func_80140D98_ovl3(-1);
            D_8015B9E0 = 0x403;
            break;
        case 1:
        case 3:
            bits = 0;
            for (i = 0; i < 5; i++) {
                if (!(p[i + 9].unk4A & 4)) {
                    bits |= 1 << i;
                }
            }
            if (arg0 == 3) {
                bits |= 0x80;
            }
            func_801405C8_ovl3(D_800A9478.unk128[D_800BD948 - 1].unk0, D_800A9478.unk128[D_800BD948 - 1].unk2, D_8015B1B0.unk14[10].unk60 & 3, bits);
            func_801420F0_ovl3();
            D_800BD948--;
            func_8010ABD8_ovl3(D_800BD948, -1, -1);
            if (arg0 == 1) {
                if (D_8015832C > 0) {
                    D_8015832C--;
                }
            }
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            if (D_8015832C > 0) {
                D_8015832C--;
            }
            D_8015B80C = 1;
            /* fall through */
        case -1:
            for (i = 0; i < 5; i++) {
                func_8012D2A0_ovl3(&p[i], 3, 0x50, 0xA0);
                p[i].unk4A &= 0xFFF9;
                p[i + 9].unk4A |= 2;
            }
            p[5].unk4A &= 0xFFF0;
            p[6].unk4A &= 0xFFF0;
            p[7].unk62 = 0;
            func_80140950_ovl3(0);
            break;
    }
    return 0x1F;
}
