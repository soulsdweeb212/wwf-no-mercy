#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x4EB];   /* N64 +0x000 */
    u8 unk2B3;          /* N64 +0x2B3 */
    u8 unk2B4;          /* N64 +0x2B4 */
    char pad2B5[0x233]; /* N64 +0x2B5 */
    s32 unk4DC;         /* N64 +0x4DC */
    s16 unk4E0[1];      /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, unk2B3) == OVL5_SCENE_PC_OFFSET(0x2B3) &&
                   offsetof(Scene, unk2B4) == OVL5_SCENE_PC_OFFSET(0x2B4) &&
                   offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x2B3];
    u8 unk2B3;
    u8 unk2B4;
    char pad2B5[0x227];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

typedef struct {
    s32 count;
    s32 rows;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 cur;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    void *arg;
    s32 (*draw)(s32, s32, Scene *);
} List;   /* 0x34, copied to D_8016D8A0 by func_80145060_ovl5 */
#ifdef TARGET_PC
/* PC: func_80145060_ovl5 copies the list as port_decls.h's ScrollList. */
_Static_assert(sizeof(List) == sizeof(ScrollList) && offsetof(List, arg) == offsetof(ScrollList, arg) &&
                   offsetof(List, draw) == offsetof(ScrollList, draw),
               "List follows ScrollList");
#endif

void func_8011D1A4_ovl5(s32, s32, s32, s32);
u8 *func_8011B518_ovl5(s32, u8 *, s32, s16 *);
u8 *func_8011B63C_ovl5(s32, u8 *, s32, s16 *);
s32 func_8011B760_ovl5(s32, u8 *, s32, s16 *);
s32 func_8011B87C_ovl5(s32, u8 *, s32, s16 *);
s32 func_8011556C_ovl5(s32, s32, Scene *);
s32 func_80115668_ovl5(s32, s32, Scene *);
s32 func_800D9DE8_ovl1(s32, s32, s16 *);
void func_80145060_ovl5(List *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern s32 D_8015031C;
extern s32 D_8016DA2C;

void func_80115338_ovl5(Scene *arg0) {
    Arg a;
    List list;
    u8 name[0x20];
    s32 id;

    func_8011D1A4_ovl5(0, 50, 320, 137);
    if (D_8015031C == 2) {
        func_8011B518_ovl5(-1, name, 0, NULL);
        id = 8;
        arg0->unk4DC = func_800D9DE8_ovl1(2, 0, arg0->unk4E0);
    } else {
        func_8011B63C_ovl5(-1, name, 0, NULL);
        id = 9;
        arg0->unk4DC = func_800D9DE8_ovl1(3, 0, arg0->unk4E0);
    }
    list.count = name[0] - arg0->unk4DC;
    list.rows = 5;
    list.x = 105;
    list.y = 90;
    list.width = 300;
    list.height = 16;
    list.unk1C = 169;
    list.unk20 = 0;
    list.unk24 = 8;
    list.unk28 = 0;
    list.arg = arg0;
    if (D_8015031C == 2) {
        list.cur = func_8011B760_ovl5(arg0->unk2B3, name, arg0->unk4DC, arg0->unk4E0);
        list.draw = func_8011556C_ovl5;
    } else {
        list.cur = func_8011B87C_ovl5(arg0->unk2B4, name, arg0->unk4DC, arg0->unk4E0);
        list.draw = func_80115668_ovl5;
    }
    func_80145060_ovl5(&list);
    func_801409D4_ovl5(1, id, 0x10, 2, 0, 1);
    a.n = 5;
    a.x = 50.0f;
    a.y = 70.0f;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
     * the addresses pass whole. */
    func_801409D4_ovl5(1, id, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(1, id, 0xB, &a, 0, 0);
#endif
    a.x = 125.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(1, id, 0xB, (intptr_t)&a, 0, 2);
    func_801409D4_ovl5(0, 10, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(1, id, 0xB, &a, 0, 2);
    func_801409D4_ovl5(0, 10, 0xB, &a, 0, 0);
#endif
    func_801409D4_ovl5(0, 0x31, 0, 0x8005, 0, 0);
    func_801409D4_ovl5(0, 0x34, 0, 0x8005, 0, 0);
    D_8016DA2C = 10;
}
