#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses the addresses of D_80150470 and D_80150478 for variables of their own; overlay 5's
 * have the mark _ovl5. */
#define D_80150470 D_80150470_ovl5
#define D_80150478 D_80150478_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page List;
#else
typedef struct List {
    s32 unk0;
    struct List *unk4;
} List;
#endif

typedef struct {
    char pad0[0x2EB];
    s8 unk2EB;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x18];   /* N64 +0x000 */
    List *unk18;       /* N64 +0x018 */
    char pad1C[0x6D8]; /* N64 +0x01C */
    Man *unk4BC;       /* N64 +0x4BC */
    s32 *unk4C0;       /* N64 +0x4C0 */
    s32 unk4C4;        /* N64 +0x4C4 */
    char pad4C8[0x14]; /* N64 +0x4C8 */
    s32 unk4DC;        /* N64 +0x4DC */
    s16 unk4E0[1];     /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x18];
    List *unk18;
    char pad1C[0x4A0];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
    char pad4C8[0x14];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;
#endif

u8 func_80138EF8_ovl5();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010783C_ovl5 */
void func_8010783C_ovl5(s32);
#endif
s32 func_800D9DE8_ovl1(s32, s32, s16 *);
s32 func_80119A60_ovl5(s8, s8 *, u8);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
s32 func_80036AD0(char *, char *, ...);
extern char D_8014C9D0[];   /* "Page %d/%d" */
extern s32 D_80150318;
extern s8 D_80150468;
extern s32 D_8015046C;
extern s8 D_80150470;
extern u8 D_80150471;
extern s8 D_80150478[101];
extern s32 D_801504E0;
extern s32 D_8016DA2C;

void func_8011A1B0_ovl5(Scene *arg0) {
    char buf[0x20];
    s8 *p;
    s8 *q;
    s32 i;

    if (func_80138EF8_ovl5()) {
        func_8010783C_ovl5(0);
        func_801409D4_ovl5(0, 0, 0x10, 10, 100, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -100, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 0x38, 0, 0x8000, -100, 0);
        arg0->unk4DC = func_800D9DE8_ovl1(1, 0, arg0->unk4E0);
        for (i = 0; i < arg0->unk4DC; i++) {
            /* empty in the ROM */
        }
        for (i = 0; i < 100; i++) {
            D_80150478[i] = i;
        }
        D_80150478[100] = -1;
        for (i = 0; i < arg0->unk4DC; i++) {
            D_80150478[arg0->unk4E0[i]] = -1;
        }
        q = D_80150478;
        p = D_80150478;
        for (i = 0; i < 100; i++, q++) {
            if (*q != -1) {
                *p = *q;
                if (p != q) {
                    *q = -1;
                }
                p++;
            }
        }
        for (i = 0; i < 100; i++) {
            /* empty in the ROM */
        }
        D_80150471 = (99 - arg0->unk4DC) / 25 + 1;
        D_8015046C = arg0->unk4BC->unk2EB;
        D_80150468 = 0;
        arg0->unk18->unk0 = 0;
        for (i = 0; i < 100; i++) {
            if (D_80150478[i] == D_8015046C) {
                D_80150468 = i / 25;
                arg0->unk18->unk0 = i % 25;
                break;
            }
        }
        D_80150318 = func_80119A60_ovl5(D_80150468, D_80150478, 1);
        if (arg0->unk18->unk0 >= D_80150318) {
            arg0->unk18->unk0 = D_80150318 - 1;
        }
        func_801390A8_ovl5(1, 0x3A, 0, 0, 45, 45, 0x4A9A, 0x4A99, -1, -1, 0x1000);
        func_801390A8_ovl5(1, 0x3B, 0, 0, 45, 45, 0x4A98, 0x4A97, 0x3A, -1, 0x1001);
        func_801409D4_ovl5(1, 0x3A, 7, 0xFF, 0, 1);
        func_801409D4_ovl5(1, 0x3B, 8, 0xFF91FF20, 0, 0);
        func_801409D4_ovl5(1, 0x3B, 0x21, 0, 0, 0);
        func_801390A8_ovl5(1, 0x34, 250, 135, 100, 100, 0x4A96, 0x4A95, -1, -1, 0x1001);
        func_801409D4_ovl5(1, 0x34, 8, 0xFF1E1E1E, 0, 0);
        func_801409D4_ovl5(1, 0x34, 0xA, -1000, 0, 0);
        func_801409D4_ovl5(1, 0x34, 0x10, 10, 0, 0);
        func_801390A8_ovl5(1, 0x37, 205, 190, 16, 16, 0x49EC, 0x49EB, -1, -1, 0);
        func_801390A8_ovl5(1, 0x38, 295, 190, 16, 16, 0x49EE, 0x49ED, 0x37, -1, 0);
        func_80036AD0(buf, D_8014C9D0, D_80150468 + 1, D_80150471);
        func_8013AB54_ovl5(1, 0x39, 250, 190, 14, 16, buf, 5, 0x37, -1);
        func_801409D4_ovl5(1, 0x37, 0x10, 10, 0, 1);
        arg0->unk4C4 = 0x80;
        D_8016DA2C = 10;
        D_80150470 = 0;
        D_801504E0 = 0;
    }
}
