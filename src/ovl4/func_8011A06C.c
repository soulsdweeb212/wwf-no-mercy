#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[4];
    u16 unk80;
    char pad82[2];
    u16 unk84;
    char pad86[0x16];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[0xC];
    s16 unkB4;
} Man;
typedef struct {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    char pad18[8];
    u16 unk20;
    u16 unk22;
    char pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

void func_800EB948(Man *, s32);
s32 func_8011241C(Man *, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
void func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012C974(Man *, Man *, s32, f32, s32);
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
void func_80132C30(Man *, s32, s32);
s32 func_80132E24(Man *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, s32);

void func_8011A06C(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *other = SLOT_PTR(Man, arg0->unk30);
    s32 anim;

    switch (man->unk18) {
    case 0:
        if (!(other->unk78 & 0x20)) {
            func_8012F848(man, 0x3162, 6);
            man->unk18 = 2;
            break;
        }
        func_80134420(man, other, 0);
        func_8012F848(man, other->unkA6 + 1, 2);
        man->unk18++;
    case 1:
        if (func_801356A4(man, 0)) {
            man->unk18++;
        }
        break;
    case 2:
        if (man->unkA2 <= 0) {
            func_8012F848(man, other->unkA6 + 1, 0);
            man->unkB4 = func_8011241C(man, other, 5);
            if (other->unk78 & 4) {
                man->unkB4 += man->unkB4 / 2;
            }
            func_80132C30(man, 0, 0);
            man->unk18++;
        }
        break;
    case 3:
        if (!(other->unk78 & 0x20)) {
            man->unk80 |= 0x280;
        }
        if (other->unk14 != 0x7F) {
            man->unk18++;
            break;
        }
        if (other->unk9C & 4) {
            func_800EB948(man, -1);
        } else if (func_80132E24(man, arg0->unk22)) {
            if (arg0->unk14 != 0) {
                man->unkB4 = 0;
            } else {
                other->unk9C |= 2;
            }
        }
        if (!(other->unk78 & 0x20)) {
            func_8012C974(man, other, 0, 2.0f, 2);
        }
        break;
    case 4:
        if (other->unk78 & 0x20) {
            anim = 0x3160;
        } else if (other->unk14 == 0x7F) {
            anim = (other->unk9C & 1) ? 0x3166 : 0x3168;
        } else {
            anim = 0x3168;
        }
        func_8012F848(man, anim, 0);
        man->unk18++;
    case 5:
        man->unk80 |= 1;
        func_8012C928(man, 2.0f, 0, 2);
        func_8012F660(arg0, 0);
        break;
    }
}
