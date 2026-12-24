#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150710 for a variable of its own; overlay 5's is D_80150710_ovl5. */
#define D_80150710 D_80150710_ovl5
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x52E];   /* N64 +0x000 */
    s16 unk2F6[0x8B]; /* N64 +0x2F6 */
    u8 pad40C[0x16];  /* N64 +0x40C */
    /* N64 +0x423: the N64 view's byte there is the low byte of the s16 at +0x422, which func_801244B0_ovl5 writes
     * (sh) and this file reads at +0x423 (lbu) to pass it on as a u8. The PC view takes the whole s16 at +0x422: the
     * u8 parameters it goes to take its low byte from the number, as the N64 reads it. */
    s16 unk423;
} Scene;
_Static_assert(offsetof(Scene, unk2F6) == OVL5_SCENE_PC_OFFSET(0x2F6) &&
                   offsetof(Scene, unk423) == OVL5_SCENE_PC_OFFSET(0x422),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x2F6];
    s16 unk2F6[0x8B];
    u8 pad40C[0x17];
    u8 unk423;
} Scene;
#endif

#ifdef TARGET_PC
/* PC: the move record is port_decls.h's MoveRecord (0x4C bytes), the type of D_80150710_ovl5 there. */
typedef MoveRecord MoveRec;
#else
typedef struct {
    u8 flags;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 name[0x40];
} MoveRec; /* 0x4C bytes */
#endif

typedef struct {
    u8 pad0[0x66];
    s16 slot;
} Move; /* 0x68 bytes */

void func_801271D4_ovl5(s16 *, s32);
void func_801272A4_ovl5(MoveRec *, s32, s16 *);
void func_801277E0_ovl5(MoveRec *, s32, u8);
void func_8012AD00_ovl5(Scene *, s32, s16, s32, f32, f32, f32, s16, s16);
void func_8012D408_ovl5(s32, s32, s32, Scene *);
s16 func_8012E550_ovl5(u8);
s16 func_8012E5AC_ovl5(u8);
#ifdef TARGET_PC
/* PC: bzero (port.h's port_bzero) needs its prototype. */
void bzero(void *dst, s32 len);
#endif

extern Move D_80148390[];
extern s32 D_80150664;
extern s32 D_80150668;
extern s32 D_801506B4;
extern s32 D_801506B8;
extern MoveRec D_801506C0;
extern MoveRec D_80150710;
extern s16 D_801507A0[3];
extern s16 D_801507A6;
extern u8 D_801507A8;
extern s32 D_8016DA28;

#define PLACE(i, state, x, y, z, angle, anim) func_8012AD00_ovl5(arg0, i, state, 4, x, y, z, angle, anim)
#define HIDE(i) func_8012AD00_ovl5(arg0, i, 0, 0x80, 0.0f, 0.0f, 0.0f, 0, 0x3089)

void func_8012878C_ovl5(Scene *arg0, s32 arg1, MoveRec *arg2) {
    s16 groups[5];
    s32 i;
    s32 j;

    if (arg2->unk6 == -1) {
        func_8012D408_ovl5(D_8016DA28, D_80150664, D_80150668, arg0);
        return;
    }
    D_801507A8 = 0;
    switch (arg1) {
    case 0 ... 0x10:
        if (arg2->unk2 & 0x80) {
            if (arg2->unk2 & 0x400) {
                PLACE(0, 1, -63.25f, 90.0f, 0.0f, -0x400, 0x2E81);
                PLACE(1, 1, -136.75f, 90.0f, 0.0f, 0x400, 0x2E82);
            } else {
                PLACE(0, 1, -136.75f, 90.0f, 0.0f, 0x400, 0x2E81);
                PLACE(1, 1, -63.25f, 90.0f, 0.0f, -0x400, 0x2E82);
            }
            HIDE(2);
            D_801507A8 = 1;
        } else if (arg2->unk2 & 0x100) {
            if (arg2->unk2 & 0x400) {
                PLACE(0, 1, -70.0f + 36.75f * 0.707095f, 90.0f, -70.0f + 36.75f * 0.707095f, -0x600, 0x2E81);
                PLACE(1, 1, -70.0f - 36.75f * 0.707095f, 90.0f, -70.0f - 36.75f * 0.707095f, 0x200, 0x2E82);
            } else {
                PLACE(0, 1, -70.0f - 36.75f * 0.707095f, 90.0f, -70.0f - 36.75f * 0.707095f, 0x200, 0x2E81);
                PLACE(1, 1, -70.0f + 36.75f * 0.707095f, 90.0f, -70.0f + 36.75f * 0.707095f, -0x600, 0x2E82);
            }
            HIDE(2);
            D_801507A8 = 1;
        } else {
            PLACE(0, 1, -36.75f, 90.0f, 0.0f, 0x400, 0x2E81);
            PLACE(1, 1, 36.75f, 90.0f, 0.0f, -0x400, 0x2E82);
            HIDE(2);
            D_801507A8 = 0;
        }
        D_801506B4 = 2;
        break;
    case 0x11 ... 0x19:
        PLACE(0, 1, -26.75f, 90.0f, 0.0f, 0x400, 0x2E85);
        PLACE(1, 1, 26.75f, 90.0f, 0.0f, 0x400, 0x2E86);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x1A:
    case 0x1B:
        PLACE(0, 1, 26.75f, 90.0f, 0.0f, 0x400, 0x2E86);
        PLACE(1, 1, -26.75f, 90.0f, 0.0f, 0x400, 0x2E85);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x23:
        PLACE(0, 1, 0.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x24 ... 0x28:
        PLACE(0, 2, -50.25f, 90.0f, 0.0f, 0x400, arg2->unk6 + 0x3322);
        PLACE(1, 2, 50.25f, 90.0f, 0.0f, -0x400, arg2->unk6 + 0x3323);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x29:
        PLACE(0, 1, 0.0f, 90.0f, 0.0f, 0x400, arg2->unk6 + 0x3322);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x2A ... 0x2D:
    case 0x30 ... 0x34:
        PLACE(0, 1, -180.0f, 90.0f, 0.0f, 0x400, func_8012E5AC_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x2E:
        if (arg2->unk2 & 0x20) {
            PLACE(0, 2, -26.0f, 90.0f, 16.5f, 0x400, arg2->unk6 + 0x3323);
            PLACE(1, 2, 26.0f, 90.0f, -16.5f, -0x400, arg2->unk6 + 0x3324);
        } else if (arg2->unk2 & 0x40) {
            PLACE(0, 2, -26.0f, 90.0f, -16.5f, 0x400, arg2->unk6 + 0x3323);
            PLACE(1, 2, 26.0f, 90.0f, 16.5f, -0x400, arg2->unk6 + 0x3324);
        } else {
            PLACE(0, 2, -50.0f, 90.0f, 0.0f, 0x400, arg2->unk6 + 0x3323);
            PLACE(1, 2, 50.0f, 90.0f, 0.0f, -0x400, arg2->unk6 + 0x3324);
        }
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x2F:
        if (arg2->unk2 & 0x20) {
            PLACE(0, 2, -26.0f, 90.0f, 16.5f, 0x400, arg2->unk6 + 0x3323);
            PLACE(1, 2, 26.0f, 90.0f, -16.5f, 0x400, arg2->unk6 + 0x3324);
        } else if (arg2->unk2 & 0x40) {
            PLACE(0, 2, -26.0f, 90.0f, -16.5f, 0x400, arg2->unk6 + 0x3323);
            PLACE(1, 2, 26.0f, 90.0f, 16.5f, 0x400, arg2->unk6 + 0x3324);
        } else {
            PLACE(0, 2, -35.0f, 90.0f, 0.0f, 0x400, arg2->unk6 + 0x3323);
            PLACE(1, 2, 35.0f, 90.0f, 0.0f, 0x400, arg2->unk6 + 0x3324);
        }
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x35:
    case 0x39:
        PLACE(0, 1, -65.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
        PLACE(1, 1, 65.0f, 90.0f, 0.0f, 0x400, 0x324D);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x36:
    case 0x3A:
        PLACE(0, 1, -65.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
        PLACE(1, 1, 65.0f, 90.0f, 0.0f, -0x400, 0x324E);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x37:
        PLACE(0, 1, -40.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
        PLACE(1, 1, 40.0f, 90.0f, 0.0f, 0x400, 0x2FAA);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x38:
        PLACE(0, 1, -65.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
        PLACE(1, 1, 65.0f, 90.0f, 0.0f, -0x400, 0x2FC3);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x3B:
    case 0x3D:
        PLACE(0, 1, -75.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
        PLACE(1, 1, 75.0f, 90.0f, 0.0f, -0x400, 0x324D);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x3C:
    case 0x3E:
        PLACE(0, 1, -75.0f, 90.0f, 0.0f, 0x400, 0x2F8B);
        PLACE(1, 1, 75.0f, 90.0f, 0.0f, 0x400, 0x324E);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x43:
    case 0x44:
    case 0x48:
    case 0x49:
        PLACE(0, 1, 140.0f, 90.0f, 140.0f, 0x200, func_8012E550_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x45:
    case 0x46:
    case 0x4A:
        PLACE(0, 1, 0.0f, 90.0f, 0.0f, 0x200, func_8012E5AC_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x47:
        PLACE(0, 1, 103.63374f, 90.0f, 103.63374f, 0x200, func_8012E5AC_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x4B ... 0x4F:
        PLACE(0, 1, 153.5f, 90.0f, 157.2f, 0x200, 0x2E89);
        PLACE(1, 1, 203.8f, 90.0f, 206.7f, -0x600, 0x2E8A);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x50 ... 0x54:
        PLACE(0, 1, 178.0f, 90.0f, 178.5f, 0x200, 0x2E8D);
        PLACE(1, 1, 199.4f, 90.0f, 199.7f, 0x200, 0x2E8E);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x55:
        PLACE(0, 1, 165.0f, 90.0f, 165.0f, 0x200, func_8012E550_ovl5(arg0->unk423));
        PLACE(1, 1, 230.0f, 90.0f, 230.0f, -0x600, 0x2F3C);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x56:
        PLACE(0, 1, 165.0f, 90.0f, 165.0f, 0x200, func_8012E550_ovl5(arg0->unk423));
        PLACE(1, 1, 222.0f, 90.0f, 222.0f, 0x200, 0x2F3C);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x57:
    case 0x59:
    case 0x5A:
    case 0x5C:
        if (arg2->unk2 & 4) {
            PLACE(0, 1, 222.0f, 90.0f, 222.0f, 0x200, 0x2F3C);
        } else {
            PLACE(0, 1, 230.0f, 90.0f, 230.0f, -0x600, 0x2F3C);
        }
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x58:
    case 0x5B:
        if (arg2->unk2 & 4) {
            PLACE(0, 1, 222.0f, 90.0f, -222.0f, 0x200, 0x2F3C);
        } else {
            PLACE(0, 1, 230.0f, 90.0f, -230.0f, -0x600, 0x2F3C);
        }
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x5D:
        PLACE(0, 1, 178.0f, 90.0f, 178.0f, 0x200, func_8012E550_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x5E:
        if (arg2->unk2 & 2) {
            PLACE(0, 1, 178.0f, 90.0f, 178.0f, -0x600, func_8012E550_ovl5(arg0->unk423));
        } else {
            PLACE(0, 1, 178.0f, 90.0f, 178.0f, 0x200, func_8012E550_ovl5(arg0->unk423));
        }
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x5F:
        PLACE(0, 1, 230.0f, 90.0f, 230.0f, -0x600, 0x2F3C);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x60:
    case 0x61:
    case 0x62:
        PLACE(0, 1, 190.7f, 90.0f, 0.0f, 0x400, 0x2E91);
        PLACE(1, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2E92);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x63:
        PLACE(0, 1, 190.7f, 90.0f, 0.0f, 0x400, 0x2E96);
        PLACE(1, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2E95);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x64:
        PLACE(0, 1, 200.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x65:
        PLACE(0, 1, 200.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x66:
    case 0x67:
        if (arg2->unk2 & 8) {
            PLACE(0, 1, -145.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg0->unk423));
        } else {
            PLACE(0, 1, 35.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg0->unk423));
        }
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x68:
        PLACE(0, 1, -58.0f, 90.0f, 0.0f, 0x400, func_8012E5AC_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x69:
        PLACE(0, 1, 72.0f, 90.0f, 0.0f, 0x400, func_8012E5AC_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x6A:
        PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2DE1);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x6B:
        PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2DE1);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x6C:
    case 0x6D:
    case 0x6E:
        if (arg2->unk2 & 0x180) {
            PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2E95);
            PLACE(1, 1, 190.7f, 90.0f, 0.0f, 0x400, 0x2E96);
            HIDE(2);
            D_801507A8 = 1;
        } else {
            PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2E95);
            PLACE(1, 1, 190.7f, 90.0f, 0.0f, 0x400, 0x2E96);
            HIDE(2);
            D_801507A8 = 0;
        }
        D_801506B4 = 2;
        break;
    case 0x6F:
        PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2E92);
        PLACE(1, 1, 190.7f, 90.0f, 0.0f, 0x400, 0x2E91);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x70:
        PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2DE1);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x71:
        PLACE(0, 1, 265.0f, 90.0f, 100.0f, 0x800, 0x2E44);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x72:
    case 0x73:
    case 0x74:
        PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2DE1);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x75:
        PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2DE1);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x77 ... 0x7B:
        PLACE(0, 2, -40.0f, 90.0f, 0.0f, 0x400, arg2->unk6 + 0x3322);
        PLACE(1, 2, 40.0f, 90.0f, 0.0f, -0x400, arg2->unk6 + 0x3323);
        HIDE(2);
        D_801506B4 = 2;
        break;
    case 0x7C ... 0x7F:
    case 0x81:
        PLACE(0, 1, 0.0f, 90.0f, 0.0f, 0x800, func_8012E550_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x82:
        PLACE(0, 2, 0.0f, 90.0f, 0.0f, 0x800, arg2->unk6 + 0x3322);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x80:
        PLACE(0, 1, 0.0f, 90.0f, 0.0f, 0x800, 0x2F8B);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x83:
        PLACE(0, 1, -40.0f, 90.0f, 50.0f, 0x555, func_8012E550_ovl5(arg0->unk423));
        PLACE(1, 1, -40.0f, 90.0f, -50.0f, 0x2AA, func_8012E550_ovl5(arg0->unk423));
        PLACE(2, 1, 40.0f, 90.0f, 0.0f, -0x400, 0x310C);
        D_801506B4 = 3;
        break;
    case 0x84:
        PLACE(0, 1, -40.0f, 90.0f, 50.0f, 0x555, func_8012E550_ovl5(arg0->unk423));
        PLACE(1, 1, -40.0f, 90.0f, -50.0f, 0x2AA, func_8012E550_ovl5(arg0->unk423));
        PLACE(2, 1, 40.0f, 90.0f, 0.0f, 0x400, 0x310C);
        D_801506B4 = 3;
        break;
    case 0x85:
        PLACE(0, 1, -80.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg0->unk423));
        PLACE(1, 1, 80.0f, 90.0f, 0.0f, -0x400, func_8012E550_ovl5(arg0->unk423));
        PLACE(2, 1, 0.0f, 90.0f, 0.0f, -0x400, 0x310C);
        D_801506B4 = 3;
        break;
    case 0x86:
        PLACE(0, 2, -50.0f, 90.0f, 50.0f, 0x555, arg2->unk6 + 0x331F);
        PLACE(1, 2, -50.0f, 90.0f, -50.0f, 0x2AA, arg2->unk6 + 0x3320);
        PLACE(2, 2, 50.0f, 90.0f, 0.0f, -0x400, arg2->unk6 + 0x3321);
        D_801506B4 = 3;
        break;
    case 0x87:
        PLACE(0, 1, 230.0f, 90.0f, 230.0f, -0x600, 0x2F3C);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x88:
        PLACE(0, 1, 230.0f, 90.0f, -230.0f, -0x600, 0x2F3C);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x89:
        PLACE(0, 1, 265.0f, 90.0f, 0.0f, -0x400, 0x2DE1);
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    case 0x8A:
        PLACE(0, 1, 0.0f, 90.0f, 0.0f, 0x800, 0x316E);
        PLACE(1, 1, 0.0f, 90.0f, -5.0f, 0x800, 0x316D);
        HIDE(2);
        D_801506B4 = 2;
        break;
    default:
        PLACE(0, 1, 0.0f, 90.0f, 0.0f, 0x400, func_8012E550_ovl5(arg0->unk423));
        HIDE(1);
        HIDE(2);
        D_801506B4 = 1;
        break;
    }
    D_801506B8 = arg1;
    D_801506C0 = *arg2;
    for (i = 0; i < 0x8B; i++) {
        if ((D_80148390 + i)->slot == D_801506C0.unk4) {
            break;
        }
    }
    if (D_801506C0.unk4 != 0) {
        func_801271D4_ovl5(groups, i);
        func_801272A4_ovl5(&D_80150710, arg0->unk2F6[i], groups);
        func_801277E0_ovl5(&D_80150710, 3, 0);
    } else {
        bzero(&D_80150710, sizeof(MoveRec));
        D_80150710.unk6 = -1;
        D_80150710.unk8 = -1;
    }
    for (j = 0; j < 3; j++) {
        D_801507A0[j] = 0;
    }
    switch (arg1) {
    case 0x24 ... 0x28:
    case 0x77 ... 0x7B:
        if (D_80150710.unk2 & 0x80) {
            if (D_80150710.unk2 & 0x400) {
                PLACE(0, 2, -49.75f, 90.0f, 0.0f, -0x400, arg2->unk6 + 0x3322);
                PLACE(1, 2, -150.25f, 90.0f, 0.0f, 0x400, arg2->unk6 + 0x3323);
            } else {
                PLACE(0, 2, -150.25f, 90.0f, 0.0f, 0x400, arg2->unk6 + 0x3322);
                PLACE(1, 2, -49.75f, 90.0f, 0.0f, -0x400, arg2->unk6 + 0x3323);
            }
            D_801507A8 = 1;
        } else if (D_80150710.unk2 & 0x100) {
            if (D_80150710.unk2 & 0x400) {
                PLACE(0, 2, -70.0f + 50.25f * 0.707095f, 90.0f, -70.0f + 50.25f * 0.707095f, -0x600, arg2->unk6 + 0x3322);
                PLACE(1, 2, -70.0f - 50.25f * 0.707095f, 90.0f, -70.0f - 50.25f * 0.707095f, 0x200, arg2->unk6 + 0x3323);
            } else {
                PLACE(0, 2, -70.0f - 50.25f * 0.707095f, 90.0f, -70.0f - 50.25f * 0.707095f, 0x200, arg2->unk6 + 0x3322);
                PLACE(1, 2, -70.0f + 50.25f * 0.707095f, 90.0f, -70.0f + 50.25f * 0.707095f, -0x600, arg2->unk6 + 0x3323);
            }
            D_801507A8 = 1;
        }
        break;
    }
    D_801507A6 = -1;
}
