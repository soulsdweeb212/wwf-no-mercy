#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150418 for a variable of its own; overlay 5's is D_80150418_ovl5 (group A's section of
 * port_decls.h). */
#define D_80150418 D_80150418_ovl5
#endif
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0x720]; /* N64 +0x000 */
    s32 unk4DC;     /* N64 +0x4DC */
    s8 unk4E0[1];   /* N64 +0x4E0 */
} Work;
_Static_assert(offsetof(Work, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Work, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Work follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0x4DC];
    s32 unk4DC;
    s8 unk4E0[1];
} Work;
#endif

s32 func_80036AD0(char *, char *, ...);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 (it reads the low 16 bits of each s32) */
s32 func_800D9AB0_ovl1(s32, s16, s16);
#endif
void func_8011BBD0_ovl5(s32, s32, s32, u8, u8 *, s32, s8 *);
#ifdef TARGET_PC
/* PC: the definition's types (group C's section of port_decls.h declares the same): the picture's and the palette's
 * resource ids are s16, which the definition narrows itself on the N64. */
void func_801390A8_ovl5(s32 layer, s32 n, s32 x, s32 y, s32 w, s32 h, s16 file, s16 palette, s32 parent, s32 brother,
                        s32 flags);
#else
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
extern char D_8014BDC4[];
extern s32 D_8015031C;
extern s32 D_80150414;
extern s32 D_80150418;
#ifdef TARGET_PC
/* PC: D_8015041F is the last byte of the s32 D_8015041C on the N64 (big-endian): its low 8 bits. */
extern s32 D_8015041C;
#define D_8015041F ((u8)D_8015041C)
#else
extern u8 D_8015041F;
#endif

s32 func_8011C328_ovl5(s32 arg0, s32 arg1, Work *arg2) {
    u8 sp30[0x20];
    char buf[0x20];

    func_8011BBD0_ovl5(D_80150414, D_80150418, arg1, D_8015041F, sp30, arg2->unk4DC, arg2->unk4E0);
    func_80036AD0(buf, D_8014BDC4, &sp30[2]);
    func_801390A8_ovl5(2, arg0, 0, 0, 0x50, 0xE, 0x4A12, 0x4A11, -1, -1, 0);
    func_8013AB54_ovl5(2, arg0 + 6, 0, 0, 0xA, 0xE, buf, 5, arg0, -1);
    return (func_800D9AB0_ovl1(4, D_8015031C - 4, sp30[0]) & 0xFF) == 1;
}
