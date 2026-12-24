#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page (its first two fields are also named cursor and back). The
 * N64 view's Node is 0x28 bytes, two page rows: unk84 is page 5, unkAC page 7 and unk19C page 0x13. */
typedef Ovl5Page Node;
typedef struct {
    s32 unk0;          /* N64 +0x000 */
    char pad4[0xA];    /* N64 +0x004 */
    u16 unkE;          /* N64 +0x00E */
    char pad10[6];     /* N64 +0x010 */
    u16 unk16;         /* N64 +0x016 */
    Node *unk18;       /* N64 +0x018 */
    Node *unk1C;       /* N64 +0x01C */
    Node pad20[5];     /* N64 +0x020: pages 0 to 4 */
    Node unk84;        /* N64 +0x084: page 5 */
    Node pad98;        /* N64 +0x098: page 6 */
    Node unkAC;        /* N64 +0x0AC: page 7 */
    Node padC0[11];    /* N64 +0x0C0: pages 8 to 0x12 */
    Node unk19C;       /* N64 +0x19C: page 0x13 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk84) == OVL5_SCENE_PC_OFFSET(0x84) &&
                   offsetof(Scene, unkAC) == OVL5_SCENE_PC_OFFSET(0xAC) &&
                   offsetof(Scene, unk19C) == OVL5_SCENE_PC_OFFSET(0x19C),
               "Scene follows Ovl5Scene");
#else
typedef struct Node {
    s32 cursor;
    struct Node *back;
    char pad8[0x20];
} Node;

typedef struct {
    s32 unk0;
    char pad4[0xA];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    Node *unk18;
    Node *unk1C;
    char pad20[0x64];
    Node unk84;
    Node unkAC;
    char padD4[0xC8];
    Node unk19C;
} Scene;
#endif

typedef struct {
    s32 n;
    f32 x;
    f32 y;
    f32 unkC;
    f32 unk10;
} Arg;

void func_80015378(s32);
void func_8001E7A4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
void func_8010CD78_ovl5(s32, Scene *);
void func_8011AF2C_ovl5(s32, s32, s32, s32);
u8 func_8011D630_ovl5(u8, Scene *);
void func_8012ADBC_ovl5(Scene *);
void func_8012D408_ovl5(s32, s32, s32, Scene *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
void func_801469D0_ovl5(s32);
extern s32 D_80150318;
extern u8 D_801503C0;
extern s32 D_8016DA28;

void func_8010D7BC_ovl5(Scene *arg0) {
    Arg pos;
    s32 old;
    s32 dir;
    s32 i;

    dir = 0;
    func_8012ADBC_ovl5(arg0);
    if (func_8011D630_ovl5(D_801503C0, arg0)) {
        return;
    }
    D_801503C0 = 0;
    if ((arg0->unkE & 0x1000) && arg0->unk0 != 7) {
        func_80108548_ovl5(0x402, 0x80);
        D_801503C0 = 2;
        return;
    }
    old = arg0->unk18->cursor;
    if (arg0->unk16 & 0x400) {
        dir = 2;
        if (++arg0->unk18->cursor >= D_80150318) {
            arg0->unk18->cursor = 0;
        }
    }
    if (arg0->unk16 & 0x800) {
        if (--arg0->unk18->cursor < 0) {
            arg0->unk18->cursor = D_80150318 - 1;
        }
        dir = 0;
    }
    if (arg0->unk18->cursor != old) {
        func_80108548_ovl5(0x401, 0x80);
        pos.n = 2;
        pos.x = 90.0f;
        pos.y = arg0->unk18->cursor * 10.0f + 91.0f;
#ifdef TARGET_PC
        /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
         * the addresses pass whole. */
        func_801409D4_ovl5(0, 0xA, 0xB, (intptr_t)&pos, 0, 0);
#else
        func_801409D4_ovl5(0, 0xA, 0xB, &pos, 0, 0);
#endif
        func_8011AF2C_ovl5((s32)pos.x, (s32)pos.y - 5, 0, dir);
        func_8011AF2C_ovl5((s32)pos.x, (s32)pos.y + 5, 0, dir);
        func_8011AF2C_ovl5((s32)pos.x - 0x28, (s32)pos.y, 1, dir);
        func_8011AF2C_ovl5((s32)pos.x + 0x28, (s32)pos.y, 1, dir);
        func_8012D408_ovl5(arg0->unk18->cursor, 0, 0, arg0);
    }
    if (arg0->unk16 & 0x10) {
        func_80108548_ovl5(0x407, 0x80);
        func_801469D0_ovl5(0);
        func_8012D408_ovl5(-1, 0, 0, arg0);
        func_8001E7A4(0);
        func_8010CD78_ovl5(1, arg0);
        arg0->unk18 = &arg0->unkAC;
        i = 0;
        while (TRUE) {
            func_80015378(i);
            i++;
            if (i >= 4) {
                break;
            }
        }
    } else if (arg0->unk16 & 0x20) {
        func_80108548_ovl5(0x407, 0x80);
        func_801469D0_ovl5(0);
        func_8012D408_ovl5(-1, 0, 0, arg0);
        func_8001E7A4(0);
        func_8010CD78_ovl5(1, arg0);
        arg0->unk18 = &arg0->unk84;
        i = 0;
        while (TRUE) {
            func_80015378(i);
            i++;
            if (i >= 4) {
                break;
            }
        }
    } else if (arg0->unkE & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        D_8016DA28 = arg0->unk18->cursor;
        if ((arg0->unk18 = &arg0->unk19C) != NULL) {
            arg0->unk19C.back = arg0->unk1C;
        }
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        if (arg0->unk0 == 7) {
            for (i = 0; i < 6; i++) {
                func_801409D4_ovl5(0, i + 0x17, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, i + 0x1D, 0xF, 5, 0, 0);
            }
            func_801409D4_ovl5(0, 0x23, 0xF, 5, 0, 3);
            func_801409D4_ovl5(0, 0x2D, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2E, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2B, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x33, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
            func_801469D0_ovl5(0);
            func_8012D408_ovl5(-1, 0, 0, arg0);
            func_8001E7A4(0);
            arg0->unk18 = arg0->unk18->back;
            i = 0;
            while (TRUE) {
                func_80015378(i);
                i++;
                if (i >= 4) {
                    break;
                }
            }
        } else {
            D_801503C0 = 4;
        }
    }
}
