#include "common.h"

typedef struct {
    u8 pad0[0x2AF];
    u8 unk2AF[0x55];
    u16 unk304;
    u8 pad306[0x12];
} Man;

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x6F8]; /* N64 +0x000 */
    Man *unk4BC;    /* N64 +0x4BC */
    s32 *unk4C0;    /* N64 +0x4C0 */
    s32 unk4C4;     /* N64 +0x4C4 */
    s32 unk4C8;     /* N64 +0x4C8 */
} Scene;
_Static_assert(offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4) &&
                   offsetof(Scene, unk4C8) == OVL5_SCENE_PC_OFFSET(0x4C8),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x4BC];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
    s32 unk4C8;
} Scene;
#endif

void bcopy(void *, void *, s32);
s32 func_8003D7C0(u8 *);
#ifdef TARGET_PC
/* PC: func_80036AD0 (sprintf) takes variable arguments, which a call reaches only through its prototype; the buffer
 * is this file's u8 text (the definition says char *). */
s32 func_80036AD0(u8 *buf, char *fmt, ...);
#else
s32 func_80036AD0(u8 *, char *, s32);
#endif
u8 *func_8000B530(s32 id, s32 costume);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 */
void func_8001AC44(u8 *, u8 *);
#endif
void func_80106FFC_ovl5(s32, u8 *);
void func_80106BEC_ovl5(u8 *, u8 *);
u8 func_80136508_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
s32 func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);
extern u8 D_8014D504[]; /* "No Data" */

s32 func_80135E4C_ovl5(Scene *arg0, u8 *arg1, u8 arg2, s32 arg3) {
    u8 data[0x50];
    u8 text[0x20];
    s32 r;
    u8 n;

    if (arg1 == NULL) {
        func_801409D4_ovl5(1, 0xB, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0xC, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0x17, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0x18, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0x1C, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0x1D, 0, 0x80, 0, 0);
        arg0->unk4C4 = 0x80;
        arg0->unk4C8 = 0x80;
        return 0;
    }
    n = arg2 + 1;
    func_80106FFC_ovl5(n, data);
    func_80106BEC_ovl5(arg0->unk4BC->unk2AF, arg1 + (n * 0x80 + 0x40));
    func_80036AD0(text, "Superstar%d", n);
    func_8013AB54_ovl5(1, 0xB, 0x4A, 0xB2, 0xA, 0x10, text, 5, -1, -1);
    if (func_8003D7C0(data) != 0) {
        func_8013AB54_ovl5(1, 0xC, 0x4A, 0xC5, 0x10, 0x10, data + 0x15, 5, -1, -1);
    } else {
        func_8013AB54_ovl5(1, 0xC, 0x4A, 0xC5, 0x10, 0x10, D_8014D504, 5, -1, -1);
    }
    func_801409D4_ovl5(1, 0xB, 0, 0x8005, 0, 0);
    func_801409D4_ovl5(1, 0xC, 0, 0x8005, 0, 0);
    func_801409D4_ovl5(1, 0x1C, 0, 0x8005, 0, 0);
    func_801409D4_ovl5(1, 0x1D, 0, 0x8005, 0, 0);
    if (func_8003D7C0(data) != 0) {
        arg0->unk4C4 = 4;
        r = 1;
    } else {
        arg0->unk4C4 = 0x80;
        r = 0;
    }
    if (arg3 != 0) {
        bcopy(func_8000B530(0xC00, 0), data, 0x4E);
        func_8001AC44(data + 0x31, arg0->unk4BC[1].unk2AF);
        arg0->unk4BC[1].unk304 |= 1;
        func_801390A8_ovl5(1, 0x17, 0xF6, 0xB6, 0x50, 0x18, 0x49A9, 0x49A8, -1, -1, 0);
        if (func_8003D7C0(data) == 0) {
            func_8013AB54_ovl5(1, 0x18, 0xF6, 0xC5, 0x10, 0x10, D_8014D504, 5, -1, -1);
        } else {
            func_8013AB54_ovl5(1, 0x18, 0xF6, 0xC5, 0x10, 0x10, data + 0x15, 5, -1, -1);
        }
        if (func_80136508_ovl5()) {
            func_801409D4_ovl5(1, 0x17, 8, -1, 0, 3);
        } else {
            func_801409D4_ovl5(1, 0x17, 8, 0xFF7F7F7F, 0, 3);
        }
        func_801409D4_ovl5(1, 0x17, 0, 0x8005, 0, 0);
        func_801409D4_ovl5(1, 0x18, 0, 0x8005, 0, 0);
        if (func_8003D7C0(data) != 0) {
            arg0->unk4C8 = 4;
        } else {
            arg0->unk4C8 = 0x80;
        }
    }
    return r;
}
