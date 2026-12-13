#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x3C];
    s32 unk3C;
    s32 unk40;
    char pad44[4];
    s32 unk48;
    char pad4C[0x34];
    u16 unk80;
    u16 unk82;
    char pad84[0x78];
    Vec3 unkFC;
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    char pad114[0x174];
    Vec3 unk288;
} Man;
typedef struct Obj {                    /* 0xB4 */
    char pad0[0x20];
    u16 unk20;
    char pad22[0x22];
    Vec3 unk44;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    char pad60[0x54];
} Obj;
typedef struct Off { s8 x; s8 z; } Off;
extern Obj D_8016AE10[];
extern Off D_80146A10[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
void func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
void func_80036140(f32 [4][4], f32, f32, f32);
void func_80038900(f32 [4][4], f32 [4][4], f32 [4][4]);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 and func_800EB6D4 */
void func_80038B20(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);
void func_800EB6D4(Man *, s32);
#endif

s32 func_8012A400(Man *man) {
    f32 m[4][4];
    f32 m2[4][4];
    Vec3 v;
    Obj *obj;
    f32 x;

    if (man->unk82 & 8) {
        obj = &D_8016AE10[man->unk3C];
        if (obj->unk20 & 0x4000) {
            man->unk80 |= 1;
        }
        func_80036140(m, obj->unk50 * (360.0 / 4096), 0.0f, obj->unk54 * (360.0 / 4096));
        func_80036140(m2, 0.0f, -obj->unk5C * (360.0 / 4096), 0.0f);
        func_80038900(m, m2, m);
        x = D_80146A10[man->unk48].x;
        if (man->unk40 == 1) {
            x = -x;
        }
        func_80038B20(m, x, 0.0f, D_80146A10[man->unk48].z, &v.x, &v.y, &v.z);
        func_8012EE14(&obj->unk44, &v, &man->unkFC);
        man->unk10C = -func_8012E13C(obj->unk58, obj->unk5C);
        if (man->unk40 == 1) {
            man->unk10C = func_8012E13C(man->unk10C, 0x800);
        }
        man->unk108 = obj->unk54;
        if (man->unk40 == 1) {
            man->unk108 = -man->unk108;
        }
        man->unk110 = func_8012E13C(-obj->unk50, -0x400);
        if (man->unk40 == 1) {
            man->unk110 = -man->unk110;
        }
        if (obj->unk20 & 8) {
            man->unk288.x = 0;
            man->unk288.z = 0;
            man->unk288.y = -20.0f;
            func_800EB6D4(man, 0xBC);
            return 1;
        }
        return 0;
    }
    return 0;
}
