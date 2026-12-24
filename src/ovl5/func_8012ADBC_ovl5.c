#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses the addresses of D_80150710 and D_80150768
 * for variables of its own; overlay 5's have the mark _ovl5. */
#define D_80150710 D_80150710_ovl5
#define D_80150768 D_80150768_ovl5
#endif

typedef struct {
    u8 pad0[0x254];
    f32 x;
    f32 y;
    f32 z;
    s32 angle;
    u8 pad264[0x90];
    s16 unk2F4;
    u8 pad2F6[8];
    s16 unk2FE;
    s16 unk300;
    u8 pad302[6];
    s32 unk308;
    u8 pad30C[0xC];
} Man; /* 0x318 bytes */

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x4];   /* N64 +0x000 */
    f32 unk4;       /* N64 +0x004 */
    f32 unk8;       /* N64 +0x008 */
    u8 padC[0x6EC]; /* N64 +0x00C */
    Man *unk4BC;    /* N64 +0x4BC */
    u8 pad4C0[0x8]; /* N64 +0x4C0 */
    s32 unk4C4[4];  /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[4];
    f32 unk4;
    f32 unk8;
    u8 padC[0x4B0];
    Man *unk4BC;
    u8 pad4C0[4];
    s32 unk4C4[4];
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
    u16 unk6;
    s16 unk8;
    s16 unkA;
    u8 name[0x40];
} MoveRec; /* 0x4C bytes */
#endif

typedef struct {
    f32 x, y, z;
    s32 angle;
} Place;

void func_80146B50_ovl5(f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011A54 */
s16 func_80011A54(s16);
#endif
u8 func_8012C6BC_ovl5(Scene *, s32);
void func_8012C794_ovl5(Scene *, u32);
u8 func_8012CC20_ovl5(Scene *, s32);
void func_8012CE3C_ovl5(Scene *, u32);
void func_8012CE80_ovl5(Scene *, s32);
u8 func_8012CED4_ovl5(Scene *, s32);
u8 func_8012CF58_ovl5(s16);
void func_8012CFA0_ovl5(Scene *, s32, f32, f32, f32);
void func_8012D0E8_ovl5(Scene *, s32, u8);
u8 func_8012D314_ovl5(Scene *, s32);
void func_8012878C_ovl5(Scene *, s32, MoveRec *);

extern s32 D_801506B4;
extern s32 D_801506B8;
extern MoveRec D_801506C0;
extern MoveRec D_80150710;
extern s16 D_8015075C[3];
extern s16 D_80150762[3];
extern u8 D_80150768;
extern Place D_80150770[3];
extern s16 D_801507A0[3];
extern s16 D_801507A6;
extern u8 D_801507A8;

#define STEP(i)                            \
    if (func_8012C6BC_ovl5(arg0, i)) {     \
        func_8012C794_ovl5(arg0, i);       \
    }

void func_8012ADBC_ovl5(Scene *arg0) {
    s32 i;
    s32 n;
    f32 speed;

    func_80146B50_ovl5(arg0->unk4 * 3.0f, arg0->unk8 * 30.0f);
    if (D_8015075C[0] == 0x1C) {
        for (i = 0; i < D_801506B4; i++) {
            arg0->unk4C4[i] = 4;
            arg0->unk4BC[i].unk308 = 4;
        }
        return;
    }
    for (i = 0; i < D_801506B4; i++) {
        if (D_801507A0[i] & 1) {
            arg0->unk4BC[i].x = (D_80150770 + i)->x;
            D_801507A0[i] &= ~1;
        }
        if (D_801507A0[i] & 2) {
            arg0->unk4BC[i].y = (D_80150770 + i)->y;
            D_801507A0[i] &= ~2;
        }
        if (D_801507A0[i] & 4) {
            arg0->unk4BC[i].z = (D_80150770 + i)->z;
            D_801507A0[i] &= ~4;
        }
        if (D_801507A0[i] & 8) {
            arg0->unk4BC[i].angle = (D_80150770 + i)->angle;
            D_801507A0[i] &= ~8;
        }
    }
    D_80150768 = 0;
    for (i = 0; i < 3; i++) {
        arg0->unk4BC[i].angle += D_80150762[i];
        D_80150762[i] = 0;
        if (arg0->unk4BC[i].angle >= 0x1000) {
            arg0->unk4BC[i].angle -= 0x1000;
        }
    }
    if (D_801507A8 != 0) {
        switch (D_801506B8) {
        case 0 ... 0x10:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 2) {
                    D_8015075C[0] = 0x19;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 1)) {
                func_8012C794_ovl5(arg0, 1);
                if (D_8015075C[1] == 2) {
                    D_8015075C[1] = 0x19;
                }
            }
            if (D_8015075C[0] == 0x1A) {
                speed = 6.0f;
                if (D_801506C0.unk2 & 0x200) {
                    speed = 12.0f;
                }
                if (D_801506C0.unk2 & 0x100) {
                    arg0->unk4BC[0].x += speed * 0.707095f;
                    arg0->unk4BC[0].z += speed * 0.707095f;
                    arg0->unk4BC[1].x += speed * 0.707095f;
                    arg0->unk4BC[1].z += speed * 0.707095f;
                    if (func_8012D314_ovl5(arg0, 0)) {
                        arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3326;
                        arg0->unk4BC[1].unk2FE = D_801506C0.unk6 + 0x3327;
                        D_8015075C[0] = 0x1B;
                        D_8015075C[1] = 0x1B;
                    }
                } else {
                    arg0->unk4BC[0].x += speed;
                    arg0->unk4BC[1].x += speed;
                    if (func_8012D314_ovl5(arg0, 1)) {
                        arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3326;
                        arg0->unk4BC[1].unk2FE = D_801506C0.unk6 + 0x3327;
                        D_8015075C[0] = 0x1B;
                        D_8015075C[1] = 0x1B;
                    }
                }
            }
            if (D_8015075C[0] == 0x1B) {
                func_8012D0E8_ovl5(arg0, D_801506B4, 1);
            }
            break;
        case 0x6C ... 0x6E:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 2) {
                    D_8015075C[0] = 0x19;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 1)) {
                func_8012C794_ovl5(arg0, 1);
                if (D_8015075C[1] == 2) {
                    D_8015075C[1] = 0x19;
                }
            }
            if (D_8015075C[0] == 0x1A) {
                speed = 4.0f;
                arg0->unk4BC[0].z += speed;
                arg0->unk4BC[1].z += speed;
                if (func_8012D314_ovl5(arg0, 2)) {
                    arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3326;
                    arg0->unk4BC[1].unk2FE = D_801506C0.unk6 + 0x3327;
                    D_8015075C[0] = 0x1B;
                    D_8015075C[1] = 0x1B;
                }
            }
            break;
        case 0x24 ... 0x28:
        case 0x77 ... 0x7B:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) {
                    arg0->unk4BC[0].unk2FE = D_80150710.unk6 + 0x3322;
                    D_8015075C[0] = 0x19;
                }
                if (D_8015075C[0] == 0x1A) {
                    arg0->unk4BC[0].unk2FE = D_80150710.unk6 + 0x3324;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 1)) {
                func_8012C794_ovl5(arg0, 1);
                if (D_8015075C[1] == 0x13 || D_8015075C[0] == 0x12) {
                    arg0->unk4BC[1].unk2FE = D_80150710.unk6 + 0x3323;
                    D_8015075C[1] = 0x19;
                }
                if (D_8015075C[1] == 0x1A) {
                    arg0->unk4BC[1].unk2FE = D_80150710.unk6 + 0x3325;
                }
            }
            if (D_8015075C[0] == 0x1A) {
                speed = 6.0f;
                if (D_80150710.unk2 & 0x200) {
                    speed = 12.0f;
                }
                if (D_80150710.unk2 & 0x100) {
                    arg0->unk4BC[0].x += speed * 0.707095f;
                    arg0->unk4BC[0].z += speed * 0.707095f;
                    arg0->unk4BC[1].x += speed * 0.707095f;
                    arg0->unk4BC[1].z += speed * 0.707095f;
                    if (func_8012D314_ovl5(arg0, 3)) {
                        arg0->unk4BC[0].unk2FE = D_80150710.unk6 + 0x3326;
                        arg0->unk4BC[1].unk2FE = D_80150710.unk6 + 0x3327;
                        D_8015075C[0] = 0x1B;
                        D_8015075C[1] = 0x1B;
                    }
                } else {
                    arg0->unk4BC[0].x += speed;
                    arg0->unk4BC[1].x += speed;
                    if (func_8012D314_ovl5(arg0, 4)) {
                        arg0->unk4BC[0].unk2FE = D_80150710.unk6 + 0x3326;
                        arg0->unk4BC[1].unk2FE = D_80150710.unk6 + 0x3327;
                        D_8015075C[0] = 0x1B;
                        D_8015075C[1] = 0x1B;
                    }
                }
            }
            if (D_8015075C[0] == 0x1B) {
                func_8012D0E8_ovl5(arg0, D_801506B4, 1);
            }
            break;
        }
    } else {
        switch (D_801506B8) {
        case 0 ... 0x19:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if ((D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) && D_801506C0.unk4 != 0) {
                    func_8012CE3C_ovl5(arg0, 0);
                    if (func_8012CF58_ovl5(D_801506C0.unk4)) {
                        func_8012CE80_ovl5(arg0, 1);
                        func_8012CE3C_ovl5(arg0, 1);
                        D_8015075C[0] = 0xD;
                        D_8015075C[1] = 0xD;
                        break;
                    }
                    func_8012C794_ovl5(arg0, 1);
                    if (arg0->unk4BC[1].unk2FE == 0x3112) {
                        D_8015075C[1] = 0x16;
                    } else {
                        D_8015075C[1] = 0x13;
                    }
                    break;
                }
            }
            if (func_8012CED4_ovl5(arg0, 0)) {
                D_8015075C[1] = 0x18;
                arg0->unk4BC[1].unk2FE = 0x3115;
                arg0->unk4BC[1].unk300 = 1;
                break;
            }
            STEP(1)
            break;
        case 0x1A:
        case 0x1B:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if ((D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) && D_801506C0.unk4 != 0) {
                    func_8012CE3C_ovl5(arg0, 0);
                    D_8015075C[0] = 0xD;
                    func_8012C794_ovl5(arg0, 1);
                    if (arg0->unk4BC[1].unk2FE == 0x3112) {
                        D_8015075C[1] = 0x16;
                    } else {
                        D_8015075C[1] = 0x13;
                    }
                    arg0->unk4BC[1].unk300 = 1;
                    break;
                }
            }
            if (func_8012CED4_ovl5(arg0, 0)) {
                D_8015075C[1] = 0x18;
                arg0->unk4BC[1].unk2FE = 0x3115;
                arg0->unk4BC[1].unk300 = 1;
                break;
            }
            STEP(1)
            break;
        case 0x24 ... 0x28:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if ((D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) && D_801506C0.unk4 != 0) {
                    func_8012CE3C_ovl5(arg0, 0);
                    if (func_8012CF58_ovl5(D_801506C0.unk4)) {
                        func_8012CE80_ovl5(arg0, 1);
                        func_8012CE3C_ovl5(arg0, 1);
                        D_8015075C[0] = 0xD;
                        D_8015075C[1] = 0xD;
                        break;
                    }
                    func_8012C794_ovl5(arg0, 1);
                    if (arg0->unk4BC[1].unk2FE == 0x3112) {
                        D_8015075C[1] = 0x16;
                    } else {
                        D_8015075C[1] = 0x13;
                    }
                    break;
                }
            }
            if (func_8012CED4_ovl5(arg0, 0)) {
                D_8015075C[1] = 0x18;
                arg0->unk4BC[1].unk2FE = 0x3115;
                arg0->unk4BC[1].unk300 = 1;
                break;
            }
            STEP(1)
            break;
        case 0x2E:
            STEP(0)
            STEP(1)
            break;
        case 0x2F:
            STEP(0)
            STEP(1)
            break;
        case 0x35 ... 0x42:
            STEP(0)
            STEP(1)
            break;
        case 0x43:
        case 0x44:
        case 0x48:
        case 0x49:
            STEP(0)
            STEP(1)
            break;
        case 0x45:
        case 0x46:
        case 0x4A:
            if (D_8015075C[0] == 1) {
                arg0->unk4BC[0].x += 12.0f * 0.707095f;
                arg0->unk4BC[0].z += 12.0f * 0.707095f;
            }
            STEP(0)
            STEP(1)
            break;
        case 0x47:
            if (D_8015075C[0] == 1) {
                arg0->unk4BC[0].x += 12.0f * 0.707095f;
                arg0->unk4BC[0].z += 12.0f * 0.707095f;
            }
            if (D_8015075C[0] == 2 && !(D_801506C0.unk2 & 0x10)) {
                if (arg0->unk4BC[0].angle < 2560.0f) {
                    arg0->unk4BC[0].angle += 4096.0f / 12;
                    if (arg0->unk4BC[0].angle > 2560.0f) {
                        arg0->unk4BC[0].angle = 0xA00;
                    }
                }
            }
            STEP(0)
            break;
        case 0x4B ... 0x4F:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 2 && (D_801506C0.unk2 & 0x10)) {
                    D_8015075C[0] = 8;
                    D_8015075C[1] = 8;
                    arg0->unk4BC[0].unk2FE = 0x2F43;
                    arg0->unk4BC[1].unk2FE = 0x2F44;
                    arg0->unk4BC[0].unk300 = 1;
                    arg0->unk4BC[1].unk300 = 1;
                    break;
                } else if (D_8015075C[0] == 8) {
                    D_8015075C[0] = 2;
                    D_8015075C[1] = 2;
                    arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3322;
                    arg0->unk4BC[1].unk2FE = D_801506C0.unk6 + 0x3323;
                    arg0->unk4BC[0].unk300 = 1;
                    arg0->unk4BC[1].unk300 = 1;
                    break;
                }
            }
            STEP(1)
            break;
        case 0x50 ... 0x54:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 2 && (D_801506C0.unk2 & 0x10)) {
                    D_8015075C[0] = 8;
                    D_8015075C[1] = 8;
                    arg0->unk4BC[0].unk2FE = 0x2F45;
                    arg0->unk4BC[1].unk2FE = 0x2F46;
                    arg0->unk4BC[0].unk300 = 1;
                    arg0->unk4BC[1].unk300 = 1;
                    break;
                } else if (D_8015075C[0] == 8) {
                    D_8015075C[0] = 2;
                    D_8015075C[1] = 2;
                    arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3322;
                    arg0->unk4BC[1].unk2FE = D_801506C0.unk6 + 0x3323;
                    arg0->unk4BC[0].unk300 = 1;
                    arg0->unk4BC[1].unk300 = 1;
                    break;
                }
            }
            STEP(1)
            break;
        case 0x55:
        case 0x56:
            STEP(0)
            STEP(1)
            break;
        case 0x57:
        case 0x59:
        case 0x87:
            func_8012CFA0_ovl5(arg0, 0, -100.0f, 0.0f, -100.0f);
            STEP(0)
            break;
        case 0x58:
            func_8012CFA0_ovl5(arg0, 0, -100.0f, -90.0f, -100.0f);
            STEP(0)
            break;
        case 0x5A:
        case 0x5C:
            func_8012CFA0_ovl5(arg0, 0, -100.0f, 0.0f, -100.0f);
            D_80150768 = 1;
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) {
                    D_8015075C[0] = 8;
                    if (D_801506C0.flags & 4) {
                        arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3326;
                    } else {
                        arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3323;
                    }
                    arg0->unk4BC[0].unk300 = 1;
                } else if (D_8015075C[0] == 8) {
                    if (func_8012CC20_ovl5(arg0, 0)) {
                        D_8015075C[0] = 0x15;
                    } else {
                        D_8015075C[0] = 0x14;
                    }
                }
            }
            break;
        case 0x5B:
            func_8012CFA0_ovl5(arg0, 0, -100.0f, -90.0f, -100.0f);
            D_80150768 = 1;
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) {
                    D_8015075C[0] = 8;
                    if (D_801506C0.flags & 4) {
                        arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3326;
                    } else {
                        arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3323;
                    }
                    arg0->unk4BC[0].unk300 = 1;
                } else if (D_8015075C[0] == 8) {
                    if (func_8012CC20_ovl5(arg0, 0)) {
                        D_8015075C[0] = 0x15;
                    } else {
                        D_8015075C[0] = 0x14;
                    }
                }
            }
            break;
        case 0x5D:
            func_8012CFA0_ovl5(arg0, 0, -50.0f, 0.0f, -50.0f);
            STEP(0)
            break;
        case 0x60 ... 0x63:
            STEP(0)
            STEP(1)
            break;
        case 0x64:
            func_8012CFA0_ovl5(arg0, 0, -90.0f, 0.0f, 0.0f);
            STEP(0)
            break;
        case 0x65:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 2) {
                    D_8015075C[0] = 8;
                    arg0->unk4BC[0].unk2FE = 0x2F47;
                    arg0->unk4BC[0].unk300 = 1;
                } else if (D_8015075C[0] == 8) {
                    D_8015075C[0] = 2;
                    arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3322;
                    arg0->unk4BC[0].unk300 = 1;
                }
            }
            break;
        case 0x2A ... 0x2D:
        case 0x30 ... 0x34:
        case 0x68:
            if (D_8015075C[0] == 1) {
                arg0->unk4BC[0].x += 12.0f;
            }
            STEP(0)
            break;
        case 0x66:
        case 0x67:
            D_80150768 = 1;
            if (func_8012C6BC_ovl5(arg0, 0) || func_80011A54(arg0->unk4BC[0].unk2F4) == 1) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13 || func_80011A54(arg0->unk4BC[0].unk2F4) == 1) {
                    D_8015075C[0] = 8;
                    arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3323;
                    arg0->unk4BC[0].unk300 = 1;
                    D_801507A0[0] = 0;
                } else if (D_8015075C[0] == 8) {
                    if (func_8012CC20_ovl5(arg0, 0)) {
                        D_8015075C[0] = 0x15;
                    } else {
                        D_8015075C[0] = 0x14;
                    }
                }
            }
            break;
        case 0x69:
            if (D_8015075C[0] == 1) {
                arg0->unk4BC[0].x += 12.0f;
            }
            func_8012CFA0_ovl5(arg0, 0, -80.0f, 0.0f, 0.0f);
            STEP(0)
            break;
        case 0x6C ... 0x6F:
            STEP(0)
            STEP(1)
            break;
        case 0x71:
            if (D_8015075C[0] == 1) {
                arg0->unk4BC[0].z -= 12.0f;
            }
            func_8012CFA0_ovl5(arg0, 0, 100.0f, 0.0f, 100.0f);
            STEP(0)
            break;
        case 0x72:
        case 0x73:
        case 0x74:
            func_8012CFA0_ovl5(arg0, 0, -100.0f, 0.0f, 0.0f);
            STEP(0)
            break;
        case 0x6A:
        case 0x6B:
        case 0x75:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) {
                    D_8015075C[0] = 0x13;
                }
            }
            break;
        case 0x77 ... 0x7B:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if ((D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) && D_801506C0.unk4 != 0) {
                    func_8012CE3C_ovl5(arg0, 0);
                    if (func_8012CF58_ovl5(D_801506C0.unk4)) {
                        func_8012CE80_ovl5(arg0, 1);
                        func_8012CE3C_ovl5(arg0, 1);
                        D_8015075C[0] = 0xD;
                        D_8015075C[1] = 0xD;
                        break;
                    }
                    func_8012C794_ovl5(arg0, 1);
                    if (arg0->unk4BC[1].unk2FE == 0x3112) {
                        D_8015075C[1] = 0x16;
                    } else {
                        D_8015075C[1] = 0x13;
                    }
                    break;
                }
            }
            if (func_8012CED4_ovl5(arg0, 0)) {
                D_8015075C[1] = 0x18;
                arg0->unk4BC[1].unk2FE = 0x3115;
                arg0->unk4BC[1].unk300 = 1;
                break;
            }
            STEP(1)
            break;
        case 0x7C ... 0x7F:
        case 0x81:
            if (D_8015075C[0] == 8) {
                D_80150768 = 1;
            }
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 0x12 || D_8015075C[0] == 0x13) {
                    if (D_801506C0.unk2 & 1) {
                        D_8015075C[0] = 8;
                        arg0->unk4BC[0].unk2FE = D_801506C0.unk6 + 0x3323;
                        arg0->unk4BC[0].unk300 = 1;
                    }
                } else if (D_8015075C[0] == 8) {
                    if (func_8012CC20_ovl5(arg0, 0)) {
                        D_8015075C[0] = 0x15;
                    } else {
                        D_8015075C[0] = 0x14;
                    }
                }
            }
            break;
        case 0x83:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 2) {
                    arg0->unk4BC[0].unk300 = 2;
                } else {
                    arg0->unk4BC[0].unk300 = 1;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 1)) {
                func_8012C794_ovl5(arg0, 1);
                if (D_8015075C[1] == 2) {
                    arg0->unk4BC[1].unk300 = 2;
                } else {
                    arg0->unk4BC[1].unk300 = 1;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 2)) {
                func_8012C794_ovl5(arg0, 2);
                if (D_8015075C[2] == 2) {
                    arg0->unk4BC[2].unk300 = 2;
                } else {
                    arg0->unk4BC[2].unk300 = 1;
                }
            }
            break;
        case 0x84:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 2) {
                    arg0->unk4BC[0].unk300 = 2;
                } else {
                    arg0->unk4BC[0].unk300 = 1;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 1)) {
                func_8012C794_ovl5(arg0, 1);
                if (D_8015075C[1] == 2) {
                    arg0->unk4BC[1].unk300 = 2;
                } else {
                    arg0->unk4BC[1].unk300 = 1;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 2)) {
                func_8012C794_ovl5(arg0, 2);
                if (D_8015075C[2] == 2) {
                    arg0->unk4BC[2].unk300 = 2;
                } else {
                    arg0->unk4BC[2].unk300 = 1;
                }
            }
            break;
        case 0x85:
            if (func_8012C6BC_ovl5(arg0, 0)) {
                func_8012C794_ovl5(arg0, 0);
                if (D_8015075C[0] == 2) {
                    arg0->unk4BC[0].unk300 = 2;
                } else {
                    arg0->unk4BC[0].unk300 = 1;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 1)) {
                func_8012C794_ovl5(arg0, 1);
                if (D_8015075C[1] == 2) {
                    arg0->unk4BC[1].unk300 = 2;
                } else {
                    arg0->unk4BC[1].unk300 = 1;
                }
            }
            if (func_8012C6BC_ovl5(arg0, 2)) {
                func_8012C794_ovl5(arg0, 2);
                if (D_8015075C[2] == 2) {
                    arg0->unk4BC[2].unk300 = 2;
                } else {
                    arg0->unk4BC[2].unk300 = 1;
                }
            }
            break;
        case 0x86:
            STEP(0)
            STEP(1)
            STEP(2)
            break;
        case 0x88:
            func_8012CFA0_ovl5(arg0, 0, -100.0f, -90.0f, -100.0f);
            STEP(0)
            break;
        case 0x89:
            func_8012CFA0_ovl5(arg0, 0, -100.0f, 0.0f, 0.0f);
            STEP(0)
            break;
        case 0x8A:
            STEP(0)
            STEP(1)
            break;
        case 0x29:
        case 0x82:
            break;
        default:
            STEP(0)
            break;
        }
    }
    switch (D_801506B8) {
    case 0x47:
    case 0x4B ... 0x75:
    case 0x87 ... 0x89:
        break;
    default:
        if (D_801507A8 == 0) {
            func_8012D0E8_ovl5(arg0, D_801506B4, 0);
        }
        break;
    }
    n = 0;
    if (D_801507A6 == -1) {
        for (i = 0; i < D_801506B4; i++) {
            if (D_8015075C[i] == 0x15 || D_8015075C[i] == 0x13 || D_8015075C[i] == 0x16 || D_8015075C[i] == 0x17) {
                n++;
            }
        }
        if (n == D_801506B4) {
            D_801507A6 = 10;
        }
    }
    if (D_801507A6 == 2) {
        for (i = 0; i < D_801506B4; i++) {
            arg0->unk4C4[i] = 0x80;
            arg0->unk4BC[i].unk308 = 0x80;
        }
    }
    if (D_801507A6 == -1) {
        for (i = 0; i < D_801506B4; i++) {
            arg0->unk4C4[i] = 4;
            arg0->unk4BC[i].unk308 = 4;
        }
    }
    if (D_801507A6 > 0) {
        if (--D_801507A6 == 0) {
            func_8012878C_ovl5(arg0, D_801506B8, &D_801506C0);
        }
    }
}
