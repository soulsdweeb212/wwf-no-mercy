#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, z; } Offset;
typedef struct {
    char pad0[0x18];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[4];
    s32 unk2C;
    char pad30[0x50];
    u16 unk80;
    char pad82[8];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    char padA4[0x28];
    s16 unkCC;
    char padCE[0x2E];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[0x154];
    Vec3 unk264;
    char pad270[0xE8];
} Man;                                  /* 0x358 */
typedef struct {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern Offset D_80146330[];
extern s32 D_8014D1D8[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 */
s32 func_800EBA84(Man *, s32, s32, s32);
#endif
void func_800EB948(Man *, s32);
s32 func_800EBCA8(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
void func_800EE1E4(Man *);
#endif
s32 func_8012C974(Man *, Man *, s32, f32, s32);
void func_8012CA34(Man *, Man *, f32, Vec3 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132374 */
s32 func_80132374(Task *, Vec3 *, s32);
#endif

void func_80112FE0(Task *arg0) {
    Vec3 offset;
    Vec3 pos;
    s32 done;
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *other = SLOT_PTR(Man, arg0->unk30);

    switch (man->unk18) {
    case 0:
        if (man->unk8A & 8) {
            func_8012F848(man, 0x2F8D, 3);
        } else {
            man->unk80 |= 1;
            man->unk8A |= 0x100;
            func_8012F848(man, func_80130364(arg0, 0, 0), 3);
        }
        man->unk18++;
        break;
    case 1:
        man->unkCC = func_800EBCA8(other, man->unk24);
        offset.x = D_80146330[man->unkCC].x;
        offset.z = D_80146330[man->unkCC].z;
        offset.y = 0.0f;
        man->unk2C = func_8012E13C(D_8014D1D8[man->unkCC], other->unk10C);
        if (other->unk8A & 1) {
            offset.x = -offset.x;
            offset.z = -offset.z;
            man->unk2C = func_8012E13C(man->unk2C, 0x800);
        }
        func_8012E374(&other->unkFC, &offset, other->unk10C, &pos);
        pos.y = man->unkFC.y;
        func_80132374(arg0, &pos, 0);
        man->unk18++;
    case 2:
        man->unk80 |= 1;
        if (!(man->unk8A & 8)) {
            man->unk8A |= 0x100;
        }
        func_8012CA34(man, other, 4.0f, &man->unk264, 0xFFFFE);
        done = func_80132374(arg0, NULL, 1);
        done += func_800EBA84(man, man->unk2C, 0x71, 0);
        if (done == 2) {
            if (!(man->unk8A & 8)) {
                func_8012F848(man, 0x2F88, 2);
            }
            man->unk18++;
        }
        break;
    case 3:
        if (man->unkA2 <= 0 || (man->unk8A & 8)) {
            if (other->unk8A & 1) {
                func_8012F848(man, man->unkCC * 2 + 0x3046, 0);
                other->unk9C |= 1;
                man->unk18++;
            } else {
                func_800EB948(man, 5);
            }
        }
        break;
    case 4:
        if (man->unkA2 <= 0) {
            func_800EB948(man, -1);
        }
        break;
    case 5:
        other->unk9C |= 2;
        func_8012F848(man, man->unkCC * 10 + 0x2FE0, 0);
        man->unk18++;
        break;
    case 6:
        func_8012C974(man, other, 0, 4.0f, 0xFFFFE);
        func_800EE1E4(SLOT_PTR(void, arg0->unk2C));
        if (man->unkA2 == 1) {
            other->unk9C |= 4;
        }
        break;
    }
}
