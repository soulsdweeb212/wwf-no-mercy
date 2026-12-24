#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
} Colors;
typedef struct { s8 pad0[0x2B0]; s8 parts[60]; } Sub;
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0x6F8]; /* N64 +0x000 */
    Sub *sub;       /* N64 +0x4BC */
} Work;
_Static_assert(offsetof(Work, sub) == OVL5_SCENE_PC_OFFSET(0x4BC),
               "Work follows Ovl5Scene");
#else
typedef struct { s8 pad0[0x4BC]; Sub *sub; } Work;
#endif

void func_8001A5C4(s16, Colors *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 (group A's section: it returns its Ovl5Resource) */
s32 func_801084CC_ovl5(s32);
#endif
extern u16 D_80150340[2][32];

u8 func_8011CFD8_ovl5(Work *arg0, s32 arg1) {
    Colors c;
    u16 *p;
    s32 i;
    s32 r;

    func_8001A5C4(0, &c);
    r = 0;
    switch (arg1) {
    case 7:
        if (arg0->sub->parts[17] != 0 || arg0->sub->parts[20] != 0) {
            r = 1;
        }
        break;
    case 4:
        r = 1;
        break;
    case 10:
        r = c.unkA;
        D_80150340[0][0] = c.unk28;
        break;
    case 11:
        r = c.unk0;
        D_80150340[0][0] = c.unkC;
        D_80150340[1][0] = c.unkE;
        break;
    case 12:
        r = c.unk1;
        D_80150340[0][0] = c.unk10;
        D_80150340[1][0] = c.unk12;
        break;
    case 14:
        r = c.unk4;
        D_80150340[0][0] = c.unk1C;
        break;
    case 15:
        r = c.unk7;
        D_80150340[0][0] = c.unk22;
        break;
    case 16:
        D_80150340[0][0] = c.unk1E;
        D_80150340[1][0] = c.unk20;
        r = c.unk5 | (c.unk6 << 1);
        break;
    case 17:
        D_80150340[0][0] = c.unk24;
        D_80150340[1][0] = c.unk26;
        r = c.unk8 | (c.unk9 << 1);
        break;
    case 18:
        r = c.unk3;
        D_80150340[0][0] = c.unk18;
        D_80150340[1][0] = c.unk1A;
        break;
    case 19:
        r = c.unk2;
        D_80150340[0][0] = c.unk14;
        D_80150340[1][0] = c.unk16;
        break;
    default:
        return 0;
    }
    if (D_80150340[0][1] == 0) {
#ifdef TARGET_PC
        /* PC: the resource's bytes start at +8 of the record on the N64, so +0x28 is their byte 0x20. 0x10F5 is a
         * palette, which stays big-endian on the PC (final-mutiny res_convert.c); the colours read here become
         * numbers, as the others of D_80150340 are, for func_80141034_ovl5's operation 0x1E. */
        p = (u16 *)(func_801084CC_ovl5(0x10F5)->data + 0x20);
        for (i = 1; i < 32; i++) {
            u16 colour = READ_BE16(p);
            D_80150340[0][i] = colour;
            D_80150340[1][i] = colour;
            p += 0x10;
        }
#else
        p = (u16 *)(func_801084CC_ovl5(0x10F5) + 0x28);
        for (i = 1; i < 32; i++) {
            D_80150340[0][i] = *p;
            D_80150340[1][i] = *p;
            p += 0x10;
        }
#endif
    }
    return r;
}
