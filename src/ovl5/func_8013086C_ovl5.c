#include "common.h"

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x700]; /* N64 +0x000 */
    s32 *unk4C0;    /* N64 +0x4C0 */
} Scene;
_Static_assert(offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x4C0];
    s32 *unk4C0;
} Scene;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 (group A's section): an Ovl5Resource * */
u8 *func_801084CC_ovl5(s16 id);
#endif
extern s32 D_801056DC;

void func_8013086C_ovl5(Scene *arg0, u8 *parts, s32 i) {
#ifdef TARGET_PC
    /* PC: the resource's bytes follow its 8-byte header (Ovl5Resource's data). */
    u8 *p = func_801084CC_ovl5(0x4AAC)->data;
#else
    u8 *p = func_801084CC_ovl5(0x4AAC) + 8;
#endif

    p += i * 12;

    if (*p != 0) {
        parts[0x3] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x6] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x9] = *p;
        *arg0->unk4C0 = -0x18;
        D_801056DC = 1;
    }
    p++;
    if (*p != 0) {
        parts[0x0] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x33] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0xF] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x1B] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x1E] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x27] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x2A] = *p;
        parts[0x2D] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x30] = *p;
    }
    p++;
    if (*p != 0) {
        parts[0x39] = *p;
        *arg0->unk4C0 = -0x19;
        D_801056DC = 2;
    }
}
