#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens and their entries are port_decls.h's MenuScreen and MenuEntry, whose fields have the names of
 * this file's views. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s32 unk10;
    Part *unk14;
} Menu;
#endif

typedef struct {
    s32 col;
    s32 row;
    s32 id;
    s32 pos;
} Cur;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    u8 pad0[0x34];
    u8 unk34;
    u8 unk35;
} Career; /* 0x36 */

typedef struct {
    u8 pad0[0x1C4];
    s32 unk1C4;
} Match;

extern Cur D_801582A0;
#ifdef TARGET_PC
/* PC: D_8015A7F0 and D_801590DC are no variables of their own: screen 30 of D_80158360, and the entries (+0x14) of
 * screen 11. */
#define D_8015A7F0 (D_80158360[30])
#define D_801590DC (D_80158360[11].unk14)
#else
extern Menu D_8015A7F0;
extern Part *D_801590DC;
#endif
extern S800AA050 D_800AA050;
extern Career D_80158170[];
extern Match D_800A8788;
#ifdef TARGET_PC
/* PC: D_8010555A is no variable of its own: it is the second of the text entry's two buffers of 0x22 bytes at
 * D_80105538 (func_8013DEE4_ovl3). */
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
#else
extern u8 D_8010555A[];
#endif
extern s32 D_80158208;
extern s32 D_8015820C;
#ifdef TARGET_PC
/* PC: D_8015B824 is no variable of its own: 0x8015B818 to 0x8015B827 is one object of four s32, and this is
 * its last. */
extern s32 D_8015B818[4];
#define D_8015B824 D_8015B818[3]
#else
extern s32 D_8015B824;
#endif
extern s32 D_8015B9E0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DDD4_ovl3 (it returns a u8) */
s32 func_8013DDD4_ovl3(s32);
#endif
void func_8013C200_ovl3(void);
s32 func_8013BA00_ovl3(s32);
s32 func_8013BABC_ovl3(s32);
void func_8013B584_ovl3(s32);
void func_8010B5D4_ovl3(s32, s32);
s32 func_8013EDB0_ovl3(u8 *);
void func_8013ED40_ovl3(s32);
void func_8013DA18_ovl3(void);
s32 func_8013C174_ovl3(s32);
s32 func_8014194C_ovl3(s32);
void func_8012ED50_ovl3(void);
void func_8012EF7C_ovl3(void);
s32 func_80130718_ovl3(void);
s32 func_8012F518_ovl3(s32);
s32 func_8013ABD0_ovl3(void);
void func_80139B48_ovl3(void);

/* func_8013EE04_ovl3 - name: finishTextEntry(stay)
 *
 * The text entry is done: stores the text (func_8013ED40_ovl3) when it is not empty (func_8013EDB0_ovl3) and acts on
 * the text's id (0x5117 a wrestler's name, 0x5112 a number, and others); returns the next menu state (0x200 to go
 * back, or stay).
 */
s32 func_8013EE04_ovl3(s32 arg0) {
    s32 ret = 0x200;
    S800AA050 *g = &D_800AA050;
    s32 flags;
    Menu *m;

    D_8015B9E0 = 0x402;
    flags = func_8013DDD4_ovl3(D_801582A0.id);
    m = &D_8015A7F0;
    if (D_801582A0.id == 0x5117) {
        func_8013C200_ovl3();
        ret = func_8013BA00_ovl3(g->unk34 | 0x80);
        func_8013BABC_ovl3(g->unk34);
        D_801590DC[10].unk62 = 0x800;
        func_8013B584_ovl3(2);
        func_8010B5D4_ovl3(0x1E, D_8015A7F0.unk4);
    } else if (D_801582A0.id == 0x5112) {
        D_80158170[g->unk38].unk34 = D_8015B824;
    } else if (func_8013EDB0_ovl3(D_8010555A) != 0 || D_801582A0.id == 0x5114) {
        func_8013ED40_ovl3(D_801582A0.id);
        switch (D_801582A0.id) {
        case 0x510C:
            break;
        case 0x5115:
            func_8010B5D4_ovl3(0x1E, m->unk4);
            ret = 0xE;
            func_8013DA18_ovl3();
            break;
        case 0x5116:
            if (D_80158208 >= 2) {
                func_8013C174_ovl3(D_80158208);
            }
            func_8014194C_ovl3(0x5117);
            ret = arg0;
            break;
        case 0x5118:
            D_800A8788.unk1C4 = 1;
            func_8010B5D4_ovl3(0x1E, m->unk4);
            func_8012ED50_ovl3();
            func_8012EF7C_ovl3();
            func_80130718_ovl3();
            ret = func_8012F518_ovl3(0);
            break;
        case 0x5119:
            func_8010B5D4_ovl3(0x1E, m->unk4);
            D_8015820C++;
            ret = func_8012F518_ovl3(0);
            break;
        case 0x5114:
            ret = func_8013ABD0_ovl3();
            break;
        }
    } else {
        D_8015B9E0 = 0x403;
        ret = arg0;
    }
    if (ret == 0x200 && (flags & 8)) {
        func_80139B48_ovl3();
    }
    return ret;
}
