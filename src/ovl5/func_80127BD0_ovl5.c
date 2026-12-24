#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x801506A0 for a variable of its own; overlay 5's is D_801506A0_ovl5. */
#define D_801506A0 D_801506A0_ovl5
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 name[0x3C];
    u8 button[0x20];
    u8 unk5F;
    u8 unk60[4];
    u8 unk64;
    s16 slot;
} Move; /* 0x68 bytes */

typedef struct {
    u8 flags;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 name[0x44];
} MoveRec; /* 0x50 bytes */

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x52E];   /* N64 +0x000 */
    s16 unk2F6[0x8C]; /* N64 +0x2F6 */
    s8 unk40E[20];    /* N64 +0x40E */
    u8 pad422[0xA6];  /* N64 +0x422 */
    s32 *unk4C0;      /* N64 +0x4C0 */
} Scene;
_Static_assert(offsetof(Scene, unk2F6) == OVL5_SCENE_PC_OFFSET(0x2F6) &&
                   offsetof(Scene, unk40E) == OVL5_SCENE_PC_OFFSET(0x40E) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x2F6];
    s16 unk2F6[0x8C];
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

extern Move D_80148390[];
extern s32 D_8016DA28;
extern s32 D_80150664;
extern s32 D_80150668;
extern s32 D_8016DA2C;
extern s16 D_801506A0[5];
extern s16 *D_801506B0;
extern u8 D_801479D8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
void func_80138FF4_ovl5(void);
void func_80145060_ovl5(List *);
s32 func_80126FFC_ovl5(s32, s32, s32);
void func_801270BC_ovl5(s16 *, s32, s32, s32);
void func_801272A4_ovl5(MoveRec *, s32, s16 *);
void func_8012743C_ovl5(MoveRec *, s32, u8);
void func_80127AD0_ovl5(s32, u8);
s32 func_80128274_ovl5(s32, s32, Scene *);
s32 func_801284EC_ovl5(s16 *, s16 *);
s32 func_801286A4_ovl5(s32);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AF70_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 and func_801409D4_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif

void func_80127BD0_ovl5(Scene *arg0) {
    List list;
    MoveRec rec;
    s32 index;
    Move *p;

    func_801409D4_ovl5(1, 0, 0, 0x80, 0, 3);
    func_80127AD0_ovl5(3, 0);
    func_80138FF4_ovl5();
    index = func_80126FFC_ovl5(D_8016DA28, D_80150664, D_80150668);
    func_801270BC_ovl5(D_801506A0, D_8016DA28, D_80150664, D_80150668);
    p = &D_80148390[index];
    D_801506B0 = func_800007D4(0x258);
    list.count = func_801284EC_ovl5(D_801506B0, D_801506A0);
    list.rows = 5;
    list.x = 90;
    list.y = 88;
    list.width = 140;
    list.height = 17;
    list.unk1C = 0xA8;
    list.unk20 = 0;
    list.unk24 = 8;
    list.unk28 = 0;
    list.cur = func_801286A4_ovl5(arg0->unk2F6[index]);
    list.draw = func_80128274_ovl5;
    list.arg = arg0;
    func_80145060_ovl5(&list);
    func_801272A4_ovl5(&rec, arg0->unk2F6[index], D_801506A0);
    func_8012743C_ovl5(&rec, 3, 0);
    if (func_801409D4_ovl5(1, 0, 0x16, 0, 0, 0) == 0) {
        func_801390A8_ovl5(1, 0, 0x5A, 0xAE, 0x90, 0xC, 0x49B6, 0x49B5, -1, -1, 0);
        func_801390A8_ovl5(1, 1, 0x5A, 0xBD, 0x90, 0x12, 0x49B8, 0x49B7, -1, 0, 0);
        func_801390A8_ovl5(1, 2, 0x5A, 0xCF, 0x90, 0x12, 0x49BA, 0x49B9, -1, 0, 0);
        if (D_801479D8 != 0) {
            func_801409D4_ovl5(1, 0, 0x10, 10, 0, 3);
            func_801409D4_ovl5(1, 0, 0xA, -10000, 0, 3);
        } else {
            func_801409D4_ovl5(1, 0, 0, 0x8005, -10000, 3);
        }
    }
    func_801409D4_ovl5(0, 0xA, 0, 0x80, 0, 0);
    arg0->unk4C0[0] = -0x10;
    func_8013B0D8_ovl5(1, 0xD, 0x5A, 0x3A, 9, 10, p->name, 5, 0, 5, 0x90, 0x1C, 0x4A16, 0x4A15, -1, -1);
    func_8013AF70_ovl5(0, 0x4F, 0x5A, 0x43, 8, 12, p->button, -1, -1);
    func_801409D4_ovl5(1, 0xD, 0xA, -10000, 0, 0);
    func_801409D4_ovl5(0, 0x4F, 0xA, -20000, 0, 0);
    func_801409D4_ovl5(1, 0xD, 0x10, 10, 0, 0);
    func_801409D4_ovl5(0, 0x4F, 0x10, 10, 0, 0);
    D_8016DA2C = 10;
}
