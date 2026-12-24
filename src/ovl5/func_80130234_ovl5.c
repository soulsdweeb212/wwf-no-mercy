#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    u8 pad264[0x4B];
    u8 unk2AF[0x4F];
    s16 unk2FE;
    s16 unk300;
    u8 pad302[0x16];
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

u8 func_80130C6C_ovl5(s16 file, s32 i, s32 *arg2, u8 *arg3, u8 *name, u8 *text, u8 *arg6, s16 *arg7, s16 *arg8);
void func_8013086C_ovl5(Scene *, u8 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
void func_8000B168(void);
void func_8000B1C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B834 */
void func_8000B834(s32, s32, u8 *);
#endif
void func_8001A4A4(s32, s32, u8 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 */
void func_8001AC44(u8 *, u8 *);
#endif
extern s32 D_801056DC;
extern s16 D_801507B0;
extern s16 D_801507C0;
extern s16 D_801507C2;
extern s8 D_801507C4;

/* Places man 1 at distance d, at 45 degrees from man 0. */
#define PLACE(d, angle) \
    arg0->unk4BC[1].unk254 = arg0->unk4BC[0].unk254 + (d) * 0.707095f; \
    arg0->unk4BC[1].unk258 = arg0->unk4BC[0].unk258; \
    arg0->unk4BC[1].unk25C = arg0->unk4BC[0].unk25C + (d) * 0.707095f; \
    arg0->unk4BC[1].unk260 = (angle)

/* Shows item i of the list on the model(s). */
void func_80130234_ovl5(Scene *arg0, s32 i) {
    u8 name[0x40];
    u8 text[0x40];
    u8 data[0x50];
    s32 price = 0;
    u8 kind = 0;
    u8 type;
    s16 a;
    s16 b;
    u8 side;

    func_80130C6C_ovl5(D_801507B0, i, &price, &kind, name, text, &type, &a, &b);
    arg0->unk4C0[0] = -15;
    arg0->unk4C0[1] = -15;
    if (type == 'A') {
        arg0->unk4C4 = 0x80;
    } else {
        arg0->unk4BC[0].unk254 = 120.0f;
        arg0->unk4BC[0].unk258 = 60.0f;
        arg0->unk4BC[0].unk25C = -750.0f;
        arg0->unk4BC[0].unk260 = 2400;
        arg0->unk4C4 = 4;
    }
    side = 0;
    if (type == 'M' && i >= 0x21) {
        arg0->unk4BC[0].unk254 = 180.0f;
        arg0->unk4BC[0].unk258 = 60.0f;
        arg0->unk4BC[0].unk25C = -500.0f;
        arg0->unk4BC[0].unk260 = 2400;
        arg0->unk4C8 = 0x80;
    } else if (type == 'M') {
        arg0->unk4BC[0].unk254 = 160.0f;
        arg0->unk4BC[0].unk258 = 60.0f;
        arg0->unk4BC[0].unk25C = -300.0f;
        arg0->unk4BC[0].unk260 = 0x200;
        if (i >= 0x20) {
            PLACE(130.0f, 0x200);
            arg0->unk4C8 = 4;
        } else if (i >= 0x1F) {
            PLACE(130.0f, -0x600);
            arg0->unk4C8 = 4;
        } else if (i >= 0x19) {
            PLACE(73.5f, -0x600);
            arg0->unk4C8 = 4;
        } else if (i >= 0x17) {
            PLACE(70.0f, 0x200);
            side = 1;
            arg0->unk4C8 = 4;
        } else if (i >= 0x15) {
            PLACE(100.0f, -0x600);
            side = 1;
            arg0->unk4C8 = 4;
        } else if (i >= 0xE) {
            PLACE(30.0f, 0x200);
            arg0->unk4C8 = 4;
        } else if (i >= 0) {
            PLACE(73.5f, -0x600);
            arg0->unk4C8 = 4;
        }
    } else {
        arg0->unk4C8 = 0x80;
    }
    func_801409D4_ovl5(1, 0xE, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0xF, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x10, 0, 0x80, 0, 0);
    func_801409D4_ovl5(1, 0x11, 0, 0x80, 0, 0);
    D_801507C0 = i;
    D_801507C2 = 0;
    D_801507C4 = 0;
    D_801056DC = 0;
    switch (type) {
    case 'C':
        func_8001A4A4(-1, 0, arg0->unk4BC->unk2AF, 1);
        func_8013086C_ovl5(arg0, arg0->unk4BC->unk2AF, a);
        break;
    case 'M':
        func_8001A4A4(-1, 0, arg0->unk4BC->unk2AF, 1);
        arg0->unk4BC[0].unk2FE = a + (side + 0x3322);
        arg0->unk4BC[0].unk300 = 0;
        arg0->unk4C0[0] = -16;
        if (i < 0x21) {
            arg0->unk4BC[1].unk2FE = a + (side + 0x3323);
            arg0->unk4BC[1].unk300 = 0;
            arg0->unk4C0[1] = -16;
        }
        if (b != 0) {
            D_801507C2 = b + 0x3322;
        }
        break;
    case 'W':
        func_8000B168();
#ifdef TARGET_PC
        /* PC: func_8000B834 fills the 0x50 bytes of data, which port_decls.h's prototype takes as char *. */
        func_8000B834(a, 0, (char *)data);
#else
        func_8000B834(a, 0, data);
#endif
        func_8000B1C4();
        func_8001AC44(data + 0x31, arg0->unk4BC->unk2AF);
        break;
    case 'A':
        if (a == 9) {
            func_801409D4_ovl5(1, 0xE, 0, 0x8005, 0, 0);
            func_801409D4_ovl5(1, 0xF, 0, 0x8005, 0, 0);
        } else {
            func_801409D4_ovl5(1, 0x10, 0, 0x8005, 0, 0);
            func_801409D4_ovl5(1, 0x11, 0, 0x8005, 0, 0);
        }
        break;
    }
}
