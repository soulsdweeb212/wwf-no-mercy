#include "common.h"

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    s32 unk0;
    struct Entry *unk4;
} Entry;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x18];   /* N64 +0x000 */
    Entry *unk18;    /* N64 +0x018 */
    u8 pad1C[0x6E0]; /* N64 +0x01C */
    s32 *unk4C0;     /* N64 +0x4C0 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x18];
    Entry *unk18;
    u8 pad1C[0x4A4];
    s32 *unk4C0;
} Scene;
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    char name[0x20];
    u8 count;
} Group; /* 0x23 bytes */

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;

extern Group D_80147D20[];
extern char *D_801479B0[];
extern s32 D_8016DA28;
extern s32 D_80150678[];
extern s32 D_80150670;
extern s32 D_80150674;
extern s32 D_8015066C;
extern s32 D_8016DA2C;
extern s16 D_8009EDD4;

void func_80138FF4_ovl5(void);
void func_8012D408_ovl5(s32, s32, s32, Scene *);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
#ifdef TARGET_PC
/* PC: the definitions' types of func_8013B0D8_ovl5 (its text is u8 *, its picture and palette ids s16) and
 * func_801409D4_ovl5 (its two values are pointer-wide integers), which group D's section of port_decls.h declares the
 * same. */
void func_8013B0D8_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 width, s32 height, u8 *text, u32 flags, s32 pictureX,
                        s32 pictureY, s32 pictureWidth, s32 pictureHeight, s16 file, s16 palette, s32 parent,
                        s32 brother);
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5();
#endif

void func_80125B90_ovl5(Scene *arg0) {
    Arg a;
    s32 i;
    s32 y;
    Group *p;

    func_80138FF4_ovl5();
    a.n = 10;
    a.x = 0.0f;
    a.y = 55.0f;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (group D's section of
     * port_decls.h), so the addresses pass whole. */
    func_801409D4_ovl5(0, 4, 0xB, (intptr_t)&a, 0, 0);
    func_801409D4_ovl5(0, 5, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 4, 0xB, &a, 0, 0);
    func_801409D4_ovl5(0, 5, 0xB, &a, 0, 0);
#endif
    a.y = 207.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 6, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 6, 0xB, &a, 0, 0);
#endif
    a.x = 320.0f;
    a.y = 55.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 7, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 7, 0xB, &a, 0, 0);
#endif
    a.x = 320.0f;
    a.y = 152.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 4, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 4, 0xE, &a, 0, 0);
#endif
    a.x = 320.0f;
    a.y = 1.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 5, 0xE, (intptr_t)&a, 0, 0);
    func_801409D4_ovl5(0, 6, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 5, 0xE, &a, 0, 0);
    func_801409D4_ovl5(0, 6, 0xE, &a, 0, 0);
#endif
    a.x = 1.0f;
    a.y = 152.0f;
#ifdef TARGET_PC
    /* PC: as above. */
    func_801409D4_ovl5(0, 7, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, 7, 0xE, &a, 0, 0);
#endif
    for (i = 0; i < 6; i++) {
        func_801409D4_ovl5(0, i + 0x17, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, i + 0x1D, 0xF, 5, 0, 0);
    }
    func_801409D4_ovl5(0, 0x23, 0xF, 5, 0, 3);
    func_801409D4_ovl5(0, 0x2D, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x2E, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x2B, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x33, 0xF, 5, 0, 0);
#ifdef TARGET_PC
    /* PC: the definition reads the text as u8 (above); the characters pass as they are. */
    func_8013B0D8_ovl5(1, 0xA, 0x5A, 0x3C, 9, 10, (u8 *)D_801479B0[D_8016DA28], 5, 0, 0, 0x90, 0x10, 0x4A16, 0x4A15,
                       -1, -1);
#else
    func_8013B0D8_ovl5(1, 0xA, 0x5A, 0x3C, 9, 10, D_801479B0[D_8016DA28], 5, 0, 0, 0x90, 0x10, 0x4A16, 0x4A15, -1, -1);
#endif
    func_801409D4_ovl5(1, 0xA, 0x10, 10, 0, 0);
    p = D_80147D20;
    while (p->unk0 != D_8016DA28) {
        p++;
    }
    i = 0;
    y = 80;
    while (p->unk0 == D_8016DA28) {
#ifdef TARGET_PC
        /* PC: as above. */
        func_8013B0D8_ovl5(1, i + 1, 0x5A, y, 12, 10, (u8 *)p->name, 0x85, 0, 1, 0x90, 4, 0x4A10, 0x4A0F, -1, -1);
#else
        func_8013B0D8_ovl5(1, i + 1, 0x5A, y, 12, 10, p->name, 0x85, 0, 1, 0x90, 4, 0x4A10, 0x4A0F, -1, -1);
#endif
        func_801409D4_ovl5(1, i + 1, 0x10, 10, 0, 0);
        i++;
        p++;
        y += 11;
    }
    arg0->unk18->unk0 = D_80150678[D_8016DA28];
    D_80150670 = i;
    D_80150674 = i;
    D_8015066C = 1;
    a.n = 2;
    a.x = 90.0f;
    a.y = arg0->unk18->unk0 * 11.0f + 81.0f;
    func_801390A8_ovl5(0, 0xA, a.x, a.y, 0x8C, 0x1E, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 100, 0);
    func_8012D408_ovl5(D_8016DA28, arg0->unk18->unk0, 0, arg0);
    arg0->unk4C0[0] = -0x10;
    D_8016DA2C = 10;
    D_8009EDD4 = 1;
}
