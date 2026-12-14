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
    s16 unkD0;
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
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_80131BD0 */
void func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
void func_80131BD0(Man *, Vec3 *);
#endif
f32 *func_8012EE4C(Vec3 *, f32, Vec3 *);
s32 func_800EDCF4(Man *, Man *);

void func_8011C9CC(Task *arg0) {
    Vec3 v0;
    Vec3 v1;
    Vec3 v2;

    switch (SLOT_PTR(Man, arg0->unk2C)->unk18) {
    case 0:
        func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x2F08, 2);
        SLOT_PTR(Man, arg0->unk2C)->unk2D8 = func_8012EA74(&SLOT_PTR(Man, arg0->unk2C)->unkFC, &SLOT_PTR(Man, arg0->unk30)->unkFC);
        func_80134420(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30), 0);
        SLOT_PTR(Man, arg0->unk2C)->unk18++;
    case 1:
        if (func_801356A4(SLOT_PTR(Man, arg0->unk2C), 0)) {
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        SLOT_PTR(Man, arg0->unk30)->unk10C = func_8012E13C(SLOT_PTR(Man, arg0->unk2C)->unk10C, 0x800);
        v0.x = 0.0f;
        v0.y = 0.0f;
        v0.z = SLOT_PTR(Man, arg0->unk2C)->unk2D8;
        func_8012E374(&SLOT_PTR(Man, arg0->unk2C)->unkFC, &v0, SLOT_PTR(Man, arg0->unk2C)->unk10C, &v1);
        v1.y = SLOT_PTR(Man, arg0->unk30)->unkFC.y;
        func_8012ECA0(&SLOT_PTR(Man, arg0->unk30)->unkFC, &v1, &v2);
        func_80131BD0(SLOT_PTR(Man, arg0->unk30), &v2);
        break;
    case 2:
        if (SLOT_PTR(Man, arg0->unk2C)->unkA2 < 2) {
            SLOT_PTR(Man, arg0->unk2C)->unk288.x = -SLOT_PTR(Wall, SLOT_PTR(Man, arg0->unk2C)->unk348)->unk18.x;
            SLOT_PTR(Man, arg0->unk2C)->unk288.y = -SLOT_PTR(Wall, SLOT_PTR(Man, arg0->unk2C)->unk348)->unk18.y;
            SLOT_PTR(Man, arg0->unk2C)->unk288.z = -SLOT_PTR(Wall, SLOT_PTR(Man, arg0->unk2C)->unk348)->unk18.z;
            func_8012EE4C(&SLOT_PTR(Man, arg0->unk2C)->unk288, 9.0f, &SLOT_PTR(Man, arg0->unk2C)->unk288);
            SLOT_PTR(Man, arg0->unk30)->unk288 = SLOT_PTR(Man, arg0->unk2C)->unk288;
            SLOT_PTR(Man, arg0->unk2C)->unkD0 = 10;
            SLOT_PTR(Man, arg0->unk2C)->unk18++;
        }
        break;
    case 3:
        func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x2F0A, 1);
        func_80131BD0(SLOT_PTR(Man, arg0->unk2C), &SLOT_PTR(Man, arg0->unk2C)->unk288);
        func_80131BD0(SLOT_PTR(Man, arg0->unk30), &SLOT_PTR(Man, arg0->unk2C)->unk288);
        if (--SLOT_PTR(Man, arg0->unk2C)->unkD0 == 0) {
            func_800EDCF4(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk30));
        }
        break;
    }
}
