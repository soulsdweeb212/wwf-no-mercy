#include "common.h"

typedef struct { s8 b[0x3F]; } Parts;
typedef struct {
    s8 pad0[0x2AC];
    u8 unk2AC;
    s8 pad2AD[2];
    Parts parts;
} Sub;
typedef struct {
    char name1[0x15];
    char name2[0xB];
    char name3[0x11];
    u8 bits[0x17];
    u16 unk48;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
} Info;
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0x490];    /* N64 +0x000 */
    s32 unk258;        /* N64 +0x258 */
    s32 unk25C;        /* N64 +0x25C */
    s8 pad260[0x8];    /* N64 +0x260 */
    char unk268[0x15]; /* N64 +0x268 */
    char unk27D[0xB];  /* N64 +0x27D */
    char unk288[0x28]; /* N64 +0x288 */
    u16 unk2B0;        /* N64 +0x2B0 */
    u8 unk2B2;         /* N64 +0x2B2 */
    u8 unk2B3;         /* N64 +0x2B3 */
    u8 unk2B4;         /* N64 +0x2B4 */
    s8 pad2B5[0x20B];  /* N64 +0x2B5 */
    Sub *sub;          /* N64 +0x4BC */
    s32 *unk4C0;       /* N64 +0x4C0 */
} Work;
_Static_assert(offsetof(Work, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Work, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Work, unk268) == OVL5_SCENE_PC_OFFSET(0x268) &&
                   offsetof(Work, unk27D) == OVL5_SCENE_PC_OFFSET(0x27D) &&
                   offsetof(Work, unk288) == OVL5_SCENE_PC_OFFSET(0x288) &&
                   offsetof(Work, unk2B0) == OVL5_SCENE_PC_OFFSET(0x2B0) &&
                   offsetof(Work, unk2B2) == OVL5_SCENE_PC_OFFSET(0x2B2) &&
                   offsetof(Work, unk2B3) == OVL5_SCENE_PC_OFFSET(0x2B3) &&
                   offsetof(Work, unk2B4) == OVL5_SCENE_PC_OFFSET(0x2B4) &&
                   offsetof(Work, sub) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Work, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0),
               "Work follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0x258];
    s32 unk258;
    s32 unk25C;
    s8 pad260[8];
    char unk268[0x15];
    char unk27D[0xB];
    char unk288[0x28];
    u16 unk2B0;
    u8 unk2B2;
    u8 unk2B3;
    u8 unk2B4;
    s8 pad2B5[0x207];
    Sub *sub;
    s32 *unk4C0;
} Work;
#endif

void bcopy(void *, void *, s32);
void func_8000B168(void);
void func_8000B1C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B834 and func_8001AC44 */
void func_8000B834(s32, s32, Info *);
void func_8001AC44(u8 *, Parts *);
#endif
s32 func_8003D7C0(char *);

void func_8011E274_ovl5(Work *arg0, s32 arg1) {
    Info info;
    Parts parts;
    s16 c;

    func_8000B168();
#ifdef TARGET_PC
    /* PC: func_8000B834 writes the record into a byte buffer (char *), which here is the Info. */
    func_8000B834(arg0->unk258, arg0->unk25C, (char *)&info);
#else
    func_8000B834(arg0->unk258, arg0->unk25C, &info);
#endif
    func_8000B1C4();
    func_8001AC44(info.bits, &parts);
    if (arg1 & 1) {
        bcopy(info.name1, arg0->unk268, func_8003D7C0(info.name1) + 1);
        bcopy(info.name2, arg0->unk27D, func_8003D7C0(info.name2) + 1);
        bcopy(info.name3, arg0->unk288, func_8003D7C0(info.name3) + 1);
        arg0->unk2B0 = info.unk48;
        arg0->unk2B2 = info.unk4A;
        arg0->unk2B3 = info.unk4B;
        arg0->unk2B4 = info.unk4C;
        arg0->sub->parts.b[0x3C] = parts.b[0x3C];
        arg0->sub->unk2AC = parts.b[0x3C];
    }
    if (arg1 & 2) {
        c = arg0->sub->parts.b[0x3C];
        arg0->sub->parts = parts;
        arg0->sub->parts.b[0x3C] = c;
        arg0->sub->unk2AC = c;
        *arg0->unk4C0 = -15;
    }
}
