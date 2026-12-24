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
    char pad0[0x2AC];
    s8 unk2AC;
    char pad2AD[0x3E];
    s8 unk2EB;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0xE];    /* N64 +0x000 */
    u16 unkE;          /* N64 +0x00E */
    char pad10[0x6];   /* N64 +0x010 */
    u16 unk16;         /* N64 +0x016 */
    List *unk18;       /* N64 +0x018 */
    char pad1C[0x6D8]; /* N64 +0x01C */
    Man *unk4BC;       /* N64 +0x4BC */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0xE];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    List *unk18;
    char pad1C[0x4A0];
    Man *unk4BC;
} Scene;
#endif

void func_800030F4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 */
void func_80108548_ovl5(s32, s32);
#endif
s32 func_80119A60_ovl5(s8, s8 *, u8);
void func_80119CB8_ovl5(s32, s32, u8);
void func_8011A078_ovl5(Scene *);
void func_8011A1B0_ovl5(Scene *);
void func_8011A704_ovl5(Scene *);
void func_8011A878_ovl5(Scene *);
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

void func_8011A9C8_ovl5(Scene *arg0) {
    char buf[0x20];
    s32 old;

    switch (D_801504E0) {
    case 1:
        func_8011A078_ovl5(arg0);
        break;
    case 2:
        func_8011A1B0_ovl5(arg0);
        break;
    case 3:
        func_8011A704_ovl5(arg0);
        break;
    case 4:
        func_8011A878_ovl5(arg0);
        break;
    case 5:
        arg0->unk18 = arg0->unk18->unk4;
        break;
    default:
        if (D_80150470 > 0) {
            D_80150470--;
            if (D_80150470 == 0) {
                func_800030F4();
                func_80036AD0(buf, D_8014C9D0, D_80150468 + 1, D_80150471);
                func_8013AB54_ovl5(1, 0x39, 250, 190, 14, 16, buf, 5, 0x37, -1);
                func_801409D4_ovl5(1, 0x39, 0, 0x8005, 0, 0);
                D_80150318 = func_80119A60_ovl5(D_80150468, D_80150478, 1);
                if (arg0->unk18->unk0 >= D_80150318) {
                    arg0->unk18->unk0 = D_80150318 - 1;
                }
                D_8016DA2C = 10;
            }
            break;
        }
        func_80119CB8_ovl5(arg0->unk18->unk0, D_8015046C, 1);
        old = arg0->unk18->unk0;
        if (arg0->unk16 & 0x400) {
            if (arg0->unk18->unk0 + 5 < D_80150318) {
                arg0->unk18->unk0 += 5;
            } else {
                arg0->unk18->unk0 %= 5;
            }
        }
        if (arg0->unk16 & 0x800) {
            if (arg0->unk18->unk0 - 5 >= 0) {
                arg0->unk18->unk0 -= 5;
            } else {
                arg0->unk18->unk0 = (D_80150318 - 1) / 5 * 5 + arg0->unk18->unk0 % 5;
                if (arg0->unk18->unk0 >= D_80150318) {
                    arg0->unk18->unk0 -= 5;
                }
            }
        }
        if (arg0->unk16 & 0x200) {
            arg0->unk18->unk0 -= 1;
            if ((arg0->unk18->unk0 + 5) % 5 == 4) {
                arg0->unk18->unk0 += 5;
                if (arg0->unk18->unk0 > D_80150318) {
                    arg0->unk18->unk0 = D_80150318 - 1;
                }
            }
        }
        if (arg0->unk16 & 0x100) {
            arg0->unk18->unk0 += 1;
            if ((arg0->unk18->unk0 + 5) % 5 == 0) {
                arg0->unk18->unk0 -= 5;
            }
            if (arg0->unk18->unk0 >= D_80150318) {
                arg0->unk18->unk0 = arg0->unk18->unk0 / 5 * 5;
            }
        }
        if (arg0->unk18->unk0 != old) {
            func_80108548_ovl5(0x401, 0x80);
            func_80119CB8_ovl5(old, 0, 0);
        }
        if (arg0->unkE & 0x20) {
            func_80108548_ovl5(0x407, 0x80);
            D_80150468--;
            if (D_80150468 < 0) {
                D_80150468 = D_80150471 - 1;
            }
            func_80119A60_ovl5(0, D_80150478, 0);
            func_801409D4_ovl5(1, 0x3A, 0, 0x80, 0, 1);
            D_80150470 = 5;
        } else if (arg0->unkE & 0x10) {
            func_80108548_ovl5(0x407, 0x80);
            D_80150468++;
            if (D_80150468 >= D_80150471) {
                D_80150468 = 0;
            }
            func_80119A60_ovl5(0, D_80150478, 0);
            func_801409D4_ovl5(1, 0x3A, 0, 0x80, 0, 1);
            D_80150470 = 5;
        } else {
            D_8015046C = D_80150478[D_80150468 * 25 + arg0->unk18->unk0];
            if (arg0->unkE & 0x8000) {
                func_80108548_ovl5(0x402, 0x80);
                arg0->unk4BC->unk2EB = D_8015046C;
                arg0->unk4BC->unk2AC = D_8015046C;
                D_801504E0 = 3;
            } else if (arg0->unkE & 0x4000) {
                func_80108548_ovl5(0x403, 0x80);
                D_801504E0 = 3;
            }
        }
        break;
    }
}
