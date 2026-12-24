#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150408 for a variable of its own; overlay 5's is D_80150408_ovl5. */
#define D_80150408 D_80150408_ovl5
#endif

typedef struct { u8 v[20]; } Ids;   /* 20 entries: the loop below reads one past the end */

#ifdef TARGET_PC
/* PC: the three bytes are port_decls.h's Ovl5Vec3b, the type of D_80150408_ovl5. */
typedef Ovl5Vec3b Vec3b;
#else
typedef struct {
    s8 x;
    s8 y;
    s8 z;
} Vec3b;
#endif

typedef struct {
    char pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    char pad264[0x84];
    Vec3b unk2E8;
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x672];  /* N64 +0x000 */
    s16 unk43A;        /* N64 +0x43A */
    char pad43C[0x84]; /* N64 +0x43C */
    Man *unk4BC;       /* N64 +0x4BC */
    s32 *unk4C0;       /* N64 +0x4C0 */
    s32 unk4C4;        /* N64 +0x4C4 */
    char pad4C8[0x14]; /* N64 +0x4C8 */
    s32 unk4DC;        /* N64 +0x4DC */
    s16 unk4E0[1];     /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, unk43A) == OVL5_SCENE_PC_OFFSET(0x43A) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x43A];
    s16 unk43A;
    char pad43C[0x80];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
    char pad4C8[0x14];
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
s32 func_80114FD0_ovl5(s32, u8 *, s32, s16 *);
s32 func_80114D54_ovl5(s32, s32, Scene *);
s32 func_800D9DE8_ovl1(s32, s32, s16 *);
void func_80145060_ovl5(List *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern Ids D_8014C5A4;
extern s32 D_80150404;
extern Vec3b D_80150408;
extern s32 D_801056DC;
extern s32 D_8016DA2C;

void func_80114A8C_ovl5(Scene *arg0) {
    Arg a;
    List list;
    u8 name[0x20];
    Ids ids = D_8014C5A4;
    s32 i;
    s32 j;
    s32 n;

    func_8011D1A4_ovl5(0, 50, 320, 137);
    n = 21;
    arg0->unk4DC = func_800D9DE8_ovl1(5, 0, arg0->unk4E0);
    for (i = 0; i < 21; i++) {
        for (j = 0; j < arg0->unk4DC; j++) {
            if (arg0->unk4E0[j] == ids.v[i]) {
                n--;
                break;
            }
        }
    }
    list.count = n;
    list.rows = 5;
    list.x = 100;
    list.y = 90;
    list.width = 300;
    list.height = 20;
    list.unk1C = 164;
    list.unk20 = 0;
    list.unk24 = 8;
    list.unk28 = 0;
    list.arg = arg0;
    list.cur = func_80114FD0_ovl5(arg0->unk43A, name, arg0->unk4DC, arg0->unk4E0);
    list.draw = func_80114D54_ovl5;
    D_80150404 = arg0->unk43A;
    func_80145060_ovl5(&list);
    func_801409D4_ovl5(1, 12, 0x10, 2, 0, 1);
    a.n = 5;
    a.x = 60.0f;
    a.y = 70.0f;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
     * the addresses pass whole. */
    func_801409D4_ovl5(1, 12, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(1, 12, 0xB, &a, 0, 0);
#endif
    a.x = 144.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(1, 12, 0xB, (intptr_t)&a, 0, 2);
#else
    func_801409D4_ovl5(1, 12, 0xB, &a, 0, 2);
#endif
    a.x = 60.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 10, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 10, 0xB, &a, 0, 0);
#endif
    arg0->unk4BC->unk254 = 111.0f;
    arg0->unk4BC->unk258 = 83.0f;
    arg0->unk4BC->unk25C = -775.0f;
    arg0->unk4BC->unk260 = 0x960;
    arg0->unk4C4 = 4;
    *arg0->unk4C0 = -25;
    D_80150408 = arg0->unk4BC->unk2E8;
    arg0->unk4BC->unk2E8.x = arg0->unk43A;
    D_8016DA2C = 10;
    D_801056DC = 2;
}
