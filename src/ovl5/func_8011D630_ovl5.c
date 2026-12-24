#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Page;
#else
typedef struct Page {
    s32 unk0;
    struct Page *unk4;
} Page;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s32 unk0;         /* N64 +0x000 */
    s8 unk4[0xA];     /* N64 +0x004 */
    u16 trig;         /* N64 +0x00E */
    s8 pad10[0x8];    /* N64 +0x010 */
    Page *unk18;      /* N64 +0x018 */
    s8 pad1C[0x470];  /* N64 +0x01C */
    s32 unk258;       /* N64 +0x258 */
    s32 unk25C;       /* N64 +0x25C */
    s8 pad260[0x8];   /* N64 +0x260 */
    u8 unk268[0x4E];  /* N64 +0x268 */
    s8 pad2B6[0x21A]; /* N64 +0x2B6 */
    s32 unk4C4;       /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Scene, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Scene, unk268) == OVL5_SCENE_PC_OFFSET(0x268) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s32 unk0;
    s8 unk4[0xA];
    u16 trig;
    s8 pad10[8];
    Page *unk18;
    s8 pad1C[0x23C];
    s32 unk258;
    s32 unk25C;
    s8 pad260[8];
    u8 unk268[0x4E];
    s8 pad2B6[0x20E];
    s32 unk4C4;
} Scene;
#endif

void bcopy(void *, void *, s32);
void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B530 */
void *func_8000B530(s32, s32);
#endif
void func_80015378(s32);
void func_8001E7A4(s16);
void func_80107160_ovl5(s32, s32);
#ifdef TARGET_PC
/* PC: the definition's types (group A's section of port_decls.h declares the same): an s16 and a u32. */
void func_80108548_ovl5(s16 arg0, u32 arg1);
#else
void func_80108548_ovl5(s32, s32);
#endif
void func_80109954_ovl5(Scene *);
void func_8010CD78_ovl5(s32, Scene *);
void func_8011D36C_ovl5(Scene *, u8 *);
void func_8011D4CC_ovl5(Scene *, u8 *);
void func_8011E274_ovl5(Scene *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801240D4_ovl5 (it takes the record as a void *) */
void func_801240D4_ovl5(Scene *, s32, s32);
#endif
void func_8012D408_ovl5(s32, s32, s32, Scene *);
#ifdef TARGET_PC
/* PC: the definition's type (group C's section of port_decls.h declares the same): an s8. */
void func_80138FE8_ovl5(s8 value);
#else
void func_80138FE8_ovl5(s32);
#endif
void func_80138FF4_ovl5(void);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
void func_8013EC90_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32);
#ifdef TARGET_PC
/* PC: the definition's types (group D's section of port_decls.h declares the same): its two values are
 * pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
void func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_801469D0_ovl5(s32);
extern s32 D_801056DC;
extern u8 D_80147986;
extern u8 D_80150301;
extern u8 D_801503C0;
extern char D_8014C118[]; /* "" */
extern char D_8014C8FC[]; /* "Would you like to" */

s32 func_8011D630_ovl5(u8 arg0, Scene *arg1) {
    char *msgs[7][2] = {
        { D_8014C118, D_8014C118 },
        { D_8014C8FC, "save this superstar?" },
        { D_8014C8FC, "save this superstar?" },
        { D_8014C8FC, "cancel this superstar?" },
        { D_8014C8FC, "cancel this superstar?" },
        { "Default?", "(Profile)" },
        { "Default?", "(Appearance)" },
    };
    s32 i;

    if (D_80147986 == 7) {
        func_8011D36C_ovl5(arg1, &D_80147986);
        return 1;
    }
    if (D_80147986 == 8) {
        func_8011D4CC_ovl5(arg1, &D_80147986);
        if (D_80147986 == 0) {
            D_801503C0 = 0;
        }
        return 1;
    }
    if (arg0 == 0) {
        return 0;
    }
    if (arg0 != D_80147986) {
        D_80147986 = arg0;
        D_80150301 = 0;
        switch (arg0) {
        case 3:
        case 4:
            func_8013EC90_ovl5(0, 0x3F, 0xA0, 0x78, 200, 100, -1, -1, 1);
            break;
        case 1:
        case 2:
        case 5:
        case 6:
        default:
            func_8013EC90_ovl5(0, 0x3F, 0xA0, 0x78, 200, 100, -1, -1, 0);
            break;
        }
        func_801409D4_ovl5(0, 0x3F, 0xA, -5000, 0, 0);
        func_8013AB54_ovl5(0, 0x40, 0xA0, 0x69, 10, 10, msgs[arg0][0], 5, -1, -1);
        func_8013AB54_ovl5(0, 0x41, 0xA0, 0x73, 10, 10, msgs[arg0][1], 5, -1, -1);
        func_801409D4_ovl5(0, 0x40, 0xA, -10000, 0, 0);
        func_801409D4_ovl5(0, 0x41, 0xA, -10000, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
        func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
        func_801409D4_ovl5(0, 0x46, 2, 0x78, 0x98, 0);
        func_801409D4_ovl5(0, 0x48, 2, 0x78, 0x98, 0);
        func_801409D4_ovl5(0, 0x3F, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x40, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x41, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x46, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x47, 0x10, 3, 0, 0);
        func_801409D4_ovl5(0, 0x49, 0x10, 3, 0, 0);
    } else {
        if ((arg1->trig & 0x200) && D_80150301 == 0) {
            func_80108548_ovl5(0x401, 0x80);
            D_80150301 = 1;
            func_801409D4_ovl5(0, 0x48, 0x24, 1, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0x24, 0, 0, 0);
        }
        if ((arg1->trig & 0x100) && D_80150301 != 0) {
            func_80108548_ovl5(0x401, 0x80);
            D_80150301 = 0;
            func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
        }
        if ((arg1->trig & 0x8000) && D_80150301 != 0) {
            switch (arg0) {
            case 0:
                break;
            case 1:
            case 2:
                D_801056DC = 0;
                func_80108548_ovl5(0x413, 0x80);
                if (arg1->unk0 == 1) {
                    func_801240D4_ovl5(arg1, arg1->unk258, arg1->unk25C);
                    func_80107160_ovl5(0, 0);
                }
                if (arg1->unk0 == 2) {
                    func_801240D4_ovl5(arg1, arg1->unk258 & 0x7FFF, arg1->unk25C);
                    for (i = 1; i < 4; i++) {
                        bcopy(arg1->unk268, func_8000B530(arg1->unk258 & 0x7FFF, i), 0x4E);
                    }
                    func_80107160_ovl5(0, 1);
                }
                func_801409D4_ovl5(0, 0x31, 0x12, 5, 0, 0);
                func_801409D4_ovl5(0, 0x34, 0x12, 5, 0, 0);
                break;
            case 3:
            case 4:
                func_801409D4_ovl5(0, 0x31, 0x12, 5, 0, 0);
                func_801409D4_ovl5(0, 0x34, 0x12, 5, 0, 0);
                D_801056DC = 0;
                break;
            case 5:
                func_8011E274_ovl5(arg1, 1);
                func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x40, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x41, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
                bzero(arg1->unk4, 0x14);
                func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
                func_80138FF4_ovl5();
                func_80109954_ovl5(arg1);
                D_80147986 = 0;
                return 0;
            case 6:
                func_8011E274_ovl5(arg1, 2);
                func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x40, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x41, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
                bzero(arg1->unk4, 0x14);
                D_80147986 = 0;
                return 0;
            }
            arg1->unk4C4 = 0x80;
            for (i = 0; i < 6; i++) {
                func_801409D4_ovl5(0, i + 0x17, 0xF, 5, 0, 0);
                func_801409D4_ovl5(0, i + 0x1D, 0xF, 5, 0, 0);
            }
            func_801409D4_ovl5(0, 0x23, 0xF, 5, 0, 3);
            func_801409D4_ovl5(0, 0x2D, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2E, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2B, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x33, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x2F, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x4C, 0x12, 5, 0, 0);
            func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x40, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x41, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
            if (arg0 == 2 || arg0 == 4) {
                func_801469D0_ovl5(0);
                func_8012D408_ovl5(-1, 0, 0, arg1);
                func_8001E7A4(0);
                func_8010CD78_ovl5(1, arg1);
                if (arg1->unk0 == 1) {
                    func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
                    func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
                    func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
                    func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
                }
                for (i = 0; i < 4; i++) {
                    func_80015378(i);
                }
                func_80138FE8_ovl5(1);
            }
            func_801409D4_ovl5(0, 0x4A, 0x12, 5, 0, 0);
            if (arg1->unk0 == 2) {
                D_80147986 = 7;
                return 1;
            }
            arg1->unk18 = arg1->unk18->unk4;
            D_80147986 = 0;
        } else if (((arg1->trig & 0x8000) && D_80150301 == 0) || (arg1->trig & 0x4000)) {
            func_80108548_ovl5(0x403, 0x80);
            func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x40, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x41, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
            D_80147986 = 0;
        }
        if (D_80147986 == 0) {
            bzero(arg1->unk4, 0x14);
            return 0;
        }
    }
    return 1;
}
