#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_801581E8_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_801581E8 D_801581E8_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x3C];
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
    u8 pad0[0x2D];
    u8 unk2D;
    u8 pad2E[8];
} Career;

void func_800E430C_ovl1(Career *);
void func_800E4218_ovl1(Career *);
void func_801396C8_ovl3(void);
void func_80139554_ovl3(s32);
void func_80139608_ovl3(void);
s32 func_8013B24C_ovl3(s32, s32, s32, s32, s32);
#ifdef TARGET_PC
/* PC: D_801595A8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#else
extern Menu D_801595A8;
#endif
extern Career D_80158170[];
extern s8 D_801581E8;

s32 func_80139A44_ovl3(s32 arg0) {
    Part *p = D_801595A8.unk14;
    s32 r = 0xF;
    s32 i;

    func_800E430C_ovl1(D_80158170);
    D_801595A8.unkA = 2;
    for (i = 0; i < 6; i++, p++) {
        p->unk4A |= 1;
    }
    p->unk4A &= 0xFFF0;
    p++;
    p->unk4A |= 1;
    p++;
    p->unk4A |= 1;
    if (arg0 != 0) {
        func_801396C8_ovl3();
        func_80139554_ovl3(arg0);
        func_800E4218_ovl1(D_80158170);
        r = func_8013B24C_ovl3(0, 9, 0xF, 0, r);
    }
    D_801595A8.unk4 = 9;
    func_80139608_ovl3();
    D_801581E8 = 1;
    return r;
}
