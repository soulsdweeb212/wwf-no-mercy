#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 and overlay 4 use the addresses of D_801503D8 and D_801503F8 for variables of their own; overlay 5's
 * have the mark _ovl5. */
#define D_801503D8 D_801503D8_ovl5
#define D_801503F8 D_801503F8_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Node;
#else
typedef struct Node {
    s32 cursor;
    struct Node *back;
    char pad8[0xC];
} Node;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;          /* N64 +0x000 */
    char pad4[0x14];   /* N64 +0x004 */
    Node *unk18;       /* N64 +0x018 */
    char pad1C[0x6E0]; /* N64 +0x01C */
    s32 *unk4C0;       /* N64 +0x4C0 */
    s32 unk4C4[1];     /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    char pad4[0x14];
    Node *unk18;
    char pad1C[0x4A4];
    s32 *unk4C0;
    s32 unk4C4[1];
} Scene;
#endif

typedef struct {
    s32 n;
    f32 x;
    f32 y;
    f32 unkC;
    f32 unk10;
} Arg;

s32 func_80036AD0(u8 *, u8 *, ...);
s32 func_8003D7C0(u8 *);
void bcopy(void *, void *, s32);
void func_80138FF4_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801390A8_ovl5 */
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
void func_8013BB54_ovl5(s32, s32, s32, s32, s32, s32, u32 *, s32, s32);
void func_8013E7D8_ovl5(s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern u8 D_80150320[];
extern u8 *D_80150330;
extern s32 D_80150334;
extern u8 D_801503D8[];
extern s32 D_801503F8;
extern u8 D_801503FC;
extern s32 D_8016DA2C;

#define copystr(src, dst) bcopy(src, dst, func_8003D7C0(src) + 1)

void func_8011217C_ovl5(Scene *arg0) {
    Arg pos;
    u8 buf[0x20];
    u8 *rows[6] = {
        "abcde fghij klmno", "pqrst uvwxy z    ", "ABCDE FGHIJ KLMNO", "PQRST UVWXY Z    ", "01234 56789      ", ".,'\"& ?!/-: ()   ",
    };
    u32 colours[4] = { 0x7F00FF00, 0x7F00FF00, 0x7F00FF00, 0x7F00FF00 };
    u8 *none = "??????";
    s32 x;
    s32 y;
    s32 i;

    func_80138FF4_ovl5();
    D_80150314 = 0x59;
    D_80150310 = 0;
    D_80150318 = 0x5A;
    func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
    arg0->unk4C4[0] = 0x80;
    func_8013AB54_ovl5(1, 0, 0x64, 0x3C, 0x10, 0x10, D_80150320, 5, -1, -1);
    func_801409D4_ovl5(1, 0, 0x10, 0xA, 0, 0);
    x = 0xA0;
    y = 0x64;
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            func_8013AB54_ovl5(1, i + 7, x, y, 0xE, 0xE, rows[i], 0x2005, -1, -1);
        } else {
            func_8013AB54_ovl5(1, i + 7, x, y, 0xE, 0xE, rows[i], 0x2005, -1, 7);
        }
        y += 0x10;
    }
    func_801409D4_ovl5(1, 7, 0x10, 0xA, 0, 3);
    copystr("                              ", D_801503D8);
    bcopy(D_80150330, D_801503D8, func_8003D7C0(D_80150330));
    if (arg0->unk0 == 2) {
        for (i = 0; i < 7; i++) {
            if (D_80150330[i] != none[i]) {
                break;
            }
        }
        if (i == 7) {
            copystr("                              ", D_801503D8);
        }
    }
    x = 0xA0 - (s32)((D_80150334 - 1) * 5.0f);
    y = 0x50;
    for (i = 0; i < D_80150334; i++) {
        func_80036AD0(buf, "%c", D_801503D8[i]);
        func_8013AB54_ovl5(1, i + 0xD, x, y, 0xA, 0xC, buf, 0x2005, -1, -1);
        func_801409D4_ovl5(1, i + 0xD, 0x10, 0xA, 0, 0);
        x += 0xA;
    }
    func_8013E7D8_ovl5(1, 5, 0xA0, 0x50, 0xA, 0xE, D_80150334);
    func_801409D4_ovl5(1, 5, 0, 5, 0xC8, 0);
    D_801503F8 = 0;
    func_8013BB54_ovl5(1, 6, 0, 0, 0xA, 0xE, colours, -1, -1);
    x = 0xA0;
    y = 0x50;
    func_801409D4_ovl5(1, 6, 2, D_801503F8 * 0xA + x - (s32)((D_80150334 - 1) * 5.0f), y, 0);
    func_801409D4_ovl5(1, 6, 0x22, 1, 0, 0);
    func_8013AB54_ovl5(1, 1, 0x4C, 0xD2, 0xA, 0xC, "Decision", 5, -1, -1);
    func_8013AB54_ovl5(1, 2, 0xA0, 0xD2, 0xA, 0xC, "Cancel", 5, -1, -1);
    func_801390A8_ovl5(1, 3, 0x4C, 0xD2, 0x40, 0x10, 0x4A24, 0x4A23, 1, -1, 0);
    func_801390A8_ovl5(1, 4, 0xA0, 0xD2, 0x40, 0x10, 0x4A28, 0x4A27, 2, -1, 0);
    func_801409D4_ovl5(1, 1, 0x10, 0xA, 0, 1);
    func_801409D4_ovl5(1, 2, 0x10, 0xA, 0, 1);
    func_801409D4_ovl5(1, 1, 0xA, -0x7D0, 0, 0);
    func_801409D4_ovl5(1, 2, 0xA, -0x7D0, 0, 0);
    func_801409D4_ovl5(1, 3, 0xA, -0x3E8, 0, 0);
    func_801409D4_ovl5(1, 4, 0xA, -0x3E8, 0, 0);
    func_801409D4_ovl5(1, 3, 8, 0xFF7F7F7F, 0, 0);
    func_801409D4_ovl5(1, 4, 8, 0xFF7F7F7F, 0, 0);
    arg0->unk18->cursor = 0x5B;
    pos.x = 160.0f;
    pos.y = 210.0f;
    func_801390A8_ovl5(0, 0xA, pos.x, pos.y, 0x64, 0x1E, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 0x64, 0);
    D_801503FC = 0;
    arg0->unk4C4[0] = 0x80;
    *arg0->unk4C0 = -0x12;
    D_8016DA2C = 0xA;
}
