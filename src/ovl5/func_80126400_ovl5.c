#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    char name[0x20];
    u8 count;
} Group; /* 0x23 bytes */

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x646];  /* N64 +0x000 */
    s8 unk40E[20];   /* N64 +0x40E */
    u8 pad422[0xA6]; /* N64 +0x422 */
    s32 *unk4C0;     /* N64 +0x4C0 */
} Scene;
_Static_assert(offsetof(Scene, unk40E) == OVL5_SCENE_PC_OFFSET(0x40E) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x40E];
    s8 unk40E[20];
    u8 pad422[0x9E];
    s32 *unk4C0;
} Scene;
#endif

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
} List;
#ifdef TARGET_PC
/* PC: func_80145060_ovl5 copies the list as port_decls.h's ScrollList. */
_Static_assert(sizeof(List) == sizeof(ScrollList) && offsetof(List, arg) == offsetof(ScrollList, arg) &&
                   offsetof(List, draw) == offsetof(ScrollList, draw),
               "List follows ScrollList");
#endif

extern Group D_80147D20[];
extern s32 D_8016DA28;
extern s32 D_80150664;
extern s32 D_801506AC;
extern s32 D_8016DA2C;
extern u8 D_801479D8;
extern u8 D_801479D9;
extern char D_8014CD74[]; /* "%d" */

void func_80138FF4_ovl5(void);
void func_80145060_ovl5(List *);
s32 func_80126D88_ovl5(s32, s32, Scene *);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: the definitions' types of func_8013B0D8_ovl5 (its text is u8 *, its picture and palette ids s16) and
 * func_801409D4_ovl5 (its two values are pointer-wide integers), which group D's section of port_decls.h declares the
 * same. The N64 C calls func_80036AD0 (the game's sprintf) without a declaration; this is its definition's. */
void func_8013B0D8_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 width, s32 height, u8 *text, u32 flags, s32 pictureX,
                        s32 pictureY, s32 pictureWidth, s32 pictureHeight, s16 file, s16 palette, s32 parent,
                        s32 brother);
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
s32 func_80036AD0(char *buf, char *fmt, ...);
#else
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5();
#endif

void func_80126400_ovl5(Scene *arg0) {
    List list;
    char buf[0x20];
    f32 scale;
    s32 i;
    s32 n;
    Group *p = D_80147D20;

    while (p->unk0 != D_8016DA28 || p->unk1 != D_80150664) {
        p++;
    }
    D_801479D9 = 0;
    func_80138FF4_ovl5();
    list.count = p->count;
    list.rows = 4;
    list.x = 90;
    list.y = 82;
    list.width = 140;
    list.height = 24;
    list.unk1C = 0xA8;
    list.unk20 = 0;
    list.unk24 = 8;
    list.unk28 = 0;
    list.cur = D_801506AC;
    list.draw = func_80126D88_ovl5;
    list.arg = arg0;
    func_80145060_ovl5(&list);
    if (func_801409D4_ovl5(1, 0, 0x16, 0, 0, 0) == 0) {
        func_801390A8_ovl5(1, 0, 0x5A, 0xAE, 0x90, 0xC, 0x49B6, 0x49B5, -1, -1, 0);
        func_801390A8_ovl5(1, 1, 0x5A, 0xBD, 0x90, 0x12, 0x49B8, 0x49B7, -1, 0, 0);
        func_801390A8_ovl5(1, 2, 0x5A, 0xCF, 0x90, 0x12, 0x49BA, 0x49B9, -1, 0, 0);
        if (D_801479D8 != 0) {
            func_801409D4_ovl5(1, 0, 0x10, 10, 0, 3);
            func_801409D4_ovl5(1, 0, 0xA, -10000, 0, 3);
        } else {
            func_801409D4_ovl5(1, 0, 0, 0x8005, -200, 3);
        }
    }
#ifdef TARGET_PC
    /* PC: the definition reads the text as u8 (above); the characters pass as they are. */
    func_8013B0D8_ovl5(1, 0xD, 0x5A, 0x3C, 9, 10, (u8 *)p->name, 5, 0, 0, 0x90, 0x10, 0x4A16, 0x4A15, -1, -1);
#else
    func_8013B0D8_ovl5(1, 0xD, 0x5A, 0x3C, 9, 10, p->name, 5, 0, 0, 0x90, 0x10, 0x4A16, 0x4A15, -1, -1);
#endif
    func_801409D4_ovl5(1, 0xD, 0xA, -10000, 0, 0);
    func_801409D4_ovl5(1, 0xD, 0x10, 10, 0, 0);
    func_801390A8_ovl5(1, 8, 0, 0, 0x18, 0x10, 0x4A0A, 0x4A09, -1, -1, 0);
    scale = 1.0f;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
     * port_decls.h), so the addresses pass whole. */
    func_801409D4_ovl5(0, 0x31, 6, (intptr_t)&scale, (intptr_t)&scale, 0);
#else
    func_801409D4_ovl5(0, 0x31, 6, &scale, &scale, 0);
#endif
    func_801409D4_ovl5(0, 0x31, 2, 0xE6, 0xDA, 0);
    func_8013AB54_ovl5(1, 0xB, 0x102, 0xDA, 8, 0x10, "Favorite :", 5, -1, -1);
    n = 20;
    for (i = 0; i < 20; i++) {
        if (arg0->unk40E[i] >= 0) {
            n--;
        }
    }
    func_80036AD0(buf, D_8014CD74, n);
    func_8013AB54_ovl5(1, 0xC, 0x120, 0xDA, 8, 0x10, buf, 5, -1, -1);
    func_801409D4_ovl5(0, 0xA, 0, 0x80, 0, 0);
    arg0->unk4C0[0] = -0x10;
    D_8016DA2C = 10;
}
