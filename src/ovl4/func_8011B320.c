#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
#ifdef TARGET_PC
/* PC: Man's unk348 holds a handle; Wall names the type of the record that it stands for. */
typedef struct { char pad0[0x18]; Vec3 unk18; char pad24[4]; u16 unk28; } Wall;
#endif
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[6];
    u16 unk82;
    u16 unk84;
    char pad86[4];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[0x24];
    s16 unkCC;
    char padCE[2];
    u16 unkD0;
    char padD2[0x2A];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x15C];
    Vec3 unk288;
    char pad294[0x44];
    f32 unk2D8;
    char pad2DC[0x6C];
    SLOT_OF(struct { char pad0[0x18]; Vec3 unk18; char pad24[4]; u16 unk28; }) unk348;
    char pad34C[8];
    SLOT_OF(void) unk354;
} Man;                                  /* 0x358 */
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern s32 D_80097EC0;
extern Vec3 D_8014D1A8[];
extern s32 D_8014D208[];
extern s32 D_8014D238[];
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EAC4 */
f32 func_8012EA74(Vec3 *, Vec3 *);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
u16 func_8012D58C(Man *, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

s32 func_8011B320(Task *arg0, s32 arg1) {
    Vec3 v;
    s32 n;

    if ((SLOT_PTR(Man, arg0->unk2C)->unk82 & 1) && (SLOT_PTR(Man, arg0->unk2C)->unk78 & 4) && (arg1 & 1)) {
        n = arg1 / 2;
        if (func_8012E0DC(func_8012E294(D_8014D208[n], SLOT_PTR(Man, arg0->unk2C)->unk10C)) < 0x300
            && func_8012EA74(&SLOT_PTR(Man, arg0->unk2C)->unkFC, &D_8014D1A8[n]) < 100.0) {
            SLOT_PTR(Man, arg0->unk30)->unk9C |= 4;
            SLOT_PTR(Man, arg0->unk2C)->unkCC = n;
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x2EDF, 2);
            return 1;
        }
    }
    func_8012EAC4(D_8014D238[arg1], 100.0f, &v);
    if (func_8012D58C(SLOT_PTR(Man, arg0->unk2C), &v) == 0) {
        return 0;
    }
#ifdef TARGET_PC
    /* PC: port_decls.h declares the last parameter f32 *. */
    func_8012EAC4(SLOT_PTR(Man, arg0->unk2C)->unk10C, 1.0f, &v.x);
#else
    func_8012EAC4(arg0->unk2C->unk10C, 1.0f, &v);
#endif
    if (func_8012EF14(&v, &SLOT_PTR(Wall, SLOT_PTR(Man, arg0->unk2C)->unk348)->unk18) > -0.707106781) {
        if ((D_80097EC0 & 0x10000) && (SLOT_PTR(Man, arg0->unk2C)->unk78 & 0x10000000)) {
            SLOT_PTR(Man, arg0->unk30)->unk354 = SLOT_PTR(Man, arg0->unk2C)->unk348;
            SLOT_PTR(Man, arg0->unk30)->unk9C |= 0x10;
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x3217, 2);
            return 1;
        }
        if (SLOT_PTR(Wall, SLOT_PTR(Man, arg0->unk2C)->unk348)->unk28 & 0x100) {
            SLOT_PTR(Man, arg0->unk30)->unk354 = SLOT_PTR(Man, arg0->unk2C)->unk348;
            SLOT_PTR(Man, arg0->unk30)->unk9C |= 8;
            func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x2EDF, 2);
            return 1;
        }
    }
    return 0;
}
