#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;
typedef struct C {
    char pad0[4];
    s32 unk4;
    s32 unk8;
    u16 unkC;
    u16 unkE;
    char pad10[0x14];
    s32 unk24;
    char pad28[0x2C];
    s16 unk54;
} C;
extern Vec3 D_8014D1A8[];
extern u16 D_8014D228[];
extern C *D_8015A6F0;
extern Vec3 D_8016B9C0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EA9C */
f32 func_8012EA74(Vec3 *, Vec3 *);
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132700 */
void func_80132700(Vec3 *, s32, Vec3 *);
#endif

s32 func_80106210(void) {
    Vec3 tmp;
    s32 next;
    s16 opp;
    Vec3 *p0;
    Vec3 *p1;
    f32 d;

    switch (D_8015A6F0->unk8) {
        case 0:
            next = D_8015A6F0->unk54 + 1;
            next = (next == 4) ? 0 : next;
            p0 = &D_8014D1A8[next];
            func_80132700(p0, func_8012EA9C(p0, &D_8016B9C0), &tmp);
            d = func_8012EA74(p0, &tmp);
            opp = D_8015A6F0->unk54 ^ 2;
            p1 = &D_8014D1A8[opp];
            func_80132700(p1, func_8012EA9C(p1, &D_8016B9C0), &tmp);
            if (func_8012EA74(p1, &tmp) < d) {
                D_8015A6F0->unkC = D_8014D228[next] | 4;
            } else {
                D_8015A6F0->unkC = D_8014D228[opp] | 4;
            }
            D_8015A6F0->unk8++;
            break;
        case 1:
            switch (D_8015A6F0->unk24) {
                case 2:
                    D_8015A6F0->unk8 = 2;
                    break;
                case 4:
                    D_8015A6F0->unk8 = 3;
                    break;
                default:
                    return 0;
            }
            break;
        case 2:
            switch (D_8015A6F0->unk24) {
                case 2:
                    break;
                case 1:
                    D_8015A6F0->unk4++;
                    break;
                case 4:
                    D_8015A6F0->unk8 = 3;
                    break;
                default:
                    return 0;
            }
            break;
        case 3:
            switch (D_8015A6F0->unk24) {
                case 2:
                    D_8015A6F0->unkE = 0xF00;
                    break;
                case 4:
                    break;
                default:
                    return 0;
            }
            break;
    }
    return 1;
}
