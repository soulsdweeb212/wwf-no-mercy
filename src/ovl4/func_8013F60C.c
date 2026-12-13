#include "common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct {
    u8 p0[0x3C]; s32 unk3C; s32 unk40; s32 unk44;
    u8 p48[0x82 - 0x48]; u16 unk82;
    u8 p84[0x120 - 0x84]; V3 pos;
} Obj;
typedef struct { u8 p0[0x22]; u16 unk22; u8 p24[8]; Obj *unk2C; } Arg;
extern u8 D_8016AE14[];
extern u8 D_8016AE24[];
extern u8 D_8016AE28[];
extern u8 D_8016AE30[];
extern u8 D_8016AE54[];
extern void func_80141880(Obj *, s32);
extern f32 func_80034EF0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012ECA0 */
extern void func_800EB6D4(Obj *, s32);
extern void func_8012ECA0(V3 *, void *, V3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
extern f32 func_8012EF14(void *, void *);
#endif
extern void func_80143B94(s32, void *);

s32 func_8013F60C(Arg *arg0) {
    f32 sp10[6];
    f32 sp28[12];
    f32 sp58[6];
    V3 sp70;
    s32 sp74;
    f32 fs0;
    s32 s2;
    s32 s3;

    if (!(arg0->unk22 & 8)) {
        return 0;
    }
    if (!(arg0->unk2C->unk82 & 5)) {
        return 0;
    }
    s2 = arg0->unk2C->unk44 - 100;
    s3 = s2 * 0xB4;
    if (*(s32 *)(D_8016AE14 + s3) != 0x19) {
        return 0;
    }
    if (*(u16 *)(D_8016AE30 + s3) & 0x4000) {
        return 0;
    }
    func_80143B94(s2, sp10);
    func_8012ECA0(&arg0->unk2C->pos, D_8016AE54 + s3, &sp70);
    sp70.y = 0;
    fs0 = func_8012EF14(sp28, &sp70);
    if (fs0 < func_80034EF0(2.443461f)) {
        if (*(s32 *)(D_8016AE24 + s3) == -1) {
            func_80141880(arg0->unk2C, 0);
            arg0->unk2C->unk3C = s2;
            arg0->unk2C->unk40 = 0;
            func_800EB6D4(arg0->unk2C, 0xAA);
            return 1;
        }
    }
    fs0 = func_8012EF14(sp58, &sp70);
    if (fs0 < func_80034EF0(2.443461f)) {
        if (*(s32 *)(D_8016AE28 + s2 * 0xB4) == -1) {
            func_80141880(arg0->unk2C, 0);
            arg0->unk2C->unk3C = s2;
            arg0->unk2C->unk40 = 1;
            func_800EB6D4(arg0->unk2C, 0xAA);
            return 1;
        }
    }
    return 0;
}
