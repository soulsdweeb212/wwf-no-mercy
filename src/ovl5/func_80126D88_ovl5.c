#include "common.h"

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

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x646]; /* N64 +0x000 */
    s8 unk40E[20];  /* N64 +0x40E */
} Scene;
_Static_assert(offsetof(Scene, unk40E) == OVL5_SCENE_PC_OFFSET(0x40E),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x40E];
    s8 unk40E[20];
} Scene;
#endif

extern Move D_80148390[];
extern s32 D_8016DA28;
extern s32 D_80150664;

void bcopy(void *, void *, s32);
s32 func_8003D7C0(u8 *);
s32 func_80126FFC_ovl5(s32, s32, s32);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
void func_8013AF70_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
#ifdef TARGET_PC
/* PC: func_80036AD0 (sprintf) takes variable arguments, which a call reaches only through its prototype; the buffer
 * is this file's u8 text (the definition says char *). */
s32 func_80036AD0(u8 *buf, char *fmt, ...);
#endif

s32 func_80126D88_ovl5(s32 arg0, s32 arg1, Scene *arg2) {
    u8 buf[0x20];
    Move *p = D_80148390;
    s32 index;
    s32 i;
    u8 found;

    while (p->unk0 != D_8016DA28 || p->unk1 != D_80150664 || p->unk2 != arg1) {
        p++;
        if (p->unk0 == 0xFF) {
            break;
        }
    }

    index = func_80126FFC_ovl5(D_8016DA28, D_80150664, arg1);
    found = 0;
    for (i = 0; i < 20; i++) {
        if (arg2->unk40E[i] == index) {
            found = 1;
            break;
        }
    }
    func_801390A8_ovl5(2, arg0, 0, 0, 0x90, 0x17, 0x4A14, 0x4A13, -1, -1, 0);
    func_801409D4_ovl5(2, arg0, 0, 0x80, 0, 0);
    func_8013AB54_ovl5(2, arg0 + 6, 0, -5, 12, 10, p->name, 0x85, arg0, -1);
    func_801409D4_ovl5(2, arg0 + 6, 0, 0x80, -100, 0);
    if (found) {
        func_80036AD0(buf, "F%s", p->button);
    } else {
        bcopy(p->button, buf, func_8003D7C0(p->button) + 1);
    }
    func_8013AF70_ovl5(2, arg0 + 12, 5, 5, 8, 12, buf, arg0, -1);
    func_801409D4_ovl5(2, arg0 + 12, 0, 0x80, -100, 0);
    return 0;
}
