#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 unk0[0x74];
    s16 unk74;
    s16 unk76;
    u8 unk78[0x10];
} Part; /* 0x88 */
#endif

typedef struct {
    u8 unk0[0x14];
    s8 unk14;
    u8 unk15[0xA];
    s8 unk1F;
    u8 unk20[0x28];
    s16 unk48;
    s8 unk4A;
    u8 unk4B;
    s8 unk4C;
} Info; /* 0x4E */

typedef struct {
    u8 unk0[0x22];
    u8 unk22[0x22];
} Names;

void bcopy(void *, void *, s32);
extern Names D_80105E18;
extern Info *D_80106510;
#ifdef TARGET_PC
/* PC: D_8015AA74 is no variable of its own: it is the entries (+0x14) of screen 32 of D_80158360. */
#define D_8015AA74 (D_80158360[32].unk14)
#else
extern Part *D_8015AA74;
#endif
extern u8 D_800F5384[];

void func_801416A0_ovl3(void) {
    Part *p = D_8015AA74;

    bcopy(D_80105E18.unk0, D_80106510->unk0, 0x14);
    bcopy(D_80105E18.unk22, D_80106510->unk15, 0xA);
    D_80106510->unk14 = D_80106510->unk1F = 0;
    D_80106510->unk4A = p[2].unk74 - 0x3C;
    D_80106510->unk48 = p[3].unk74 - 0xC8;
    D_80106510->unk4B = D_800F5384[p[6].unk74];
    D_80106510->unk4C = p[7].unk74;
}
