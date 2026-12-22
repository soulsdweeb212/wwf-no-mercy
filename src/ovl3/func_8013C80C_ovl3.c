#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and their entries are port_decls.h's MenuScreen and MenuEntry, whose fields have the names of
 * this file's views. D_80159338, D_8015934C and D_80159342 are no variables of their own: screen 13 of D_80158360,
 * its +0x14 and its +0xA (stored into, so its u16 gives the N64's bytes); D_8014BD80 is row 62 of D_8014BA98. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#define D_80159338 (D_80158360[13])
#define D_8015934C (D_80158360[13].unk14)
#define D_80159342 (D_80158360[13].unkA)
#define D_8014BD80 (&D_8014BA98[62])
#else
typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0xE];
    u16 unk5A;
    u8 pad5C[4];
    u16 unk60;
    u16 unk62;
    void *unk64;
    void *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

extern Part *D_8015934C;
extern s16 D_80159342;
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

extern Menu D_80159338;
extern u8 D_8014BD80[];
#endif

s32 func_8013C5B0_ovl3(s32);

s32 func_8013C80C_ovl3(void) {
    Part *p = D_8015934C;

    D_80159342 = 2;
    p += 8;
    p->unk60 = 0x3300;
    p->unk68 = D_8014BD80;
    p->unk44 = 0;
    p->unk4A &= 0xFFF0;
    p->unk62 = func_8013C5B0_ovl3(0);
    p->unk74 = 0;
    p->unk76 = p->unk62 - 8;
    D_80159338.unk4 = 0;
    return 0xD;
}
