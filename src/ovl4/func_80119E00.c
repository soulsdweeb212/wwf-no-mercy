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
    char padA4[0x58];
    Vec3f unkFC;
} Man;
typedef struct {
    s32 unk0;
    char pad4[0x1C];
    u16 unk20;
    u16 unk22;
    char pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern f32 D_80159240[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB760 */
void func_800EB760(Man *);
#endif
void func_800EB948(Man *, s32);
s32 func_800ED9C4(void);
void func_8011A2E4(Man *, Man *, s32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012EA74 */
void func_8012C928(Man *, f32, s32, s32);
f32 func_8012EA74(Vec3f *, Vec3f *);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
void func_8012F848(Man *, s32, s32);
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, s32);

void func_80119E00(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 anim;

    switch (man->unk18) {
    case 0:
        man->unk80 |= 1;
        anim = 0x3161;
        if (man->unk78 & 0x20) {
            anim = 0x315B;
        }
        if ((man->unk78 & 0x180) == 0x180) {
            man->unk84 |= 0x20;
            func_80134420(man, SLOT_PTR(Man, arg0->unk30), 0);
        }
        func_8012F848(man, anim, 2);
        man->unk18++;
    case 1:
        if (man->unk84 & 0x20) {
            func_801356A4(man, 0);
        }
        if (man->unkA2 <= 0) {
            D_80159240[arg0->unk0] = func_8012EA74(&man->unkFC, &SLOT_PTR(Man, arg0->unk30)->unkFC);
            anim = 0x3163;
            if (man->unk78 & 0x20) {
                anim = 0x315D;
            }
            func_8012F848(man, anim, 0);
            man->unk18++;
        }
        break;
    case 2:
        if (!(man->unk78 & 0x20)) {
            man->unk80 |= 0x240;
        }
        if (SLOT_PTR(Man, arg0->unk30)->unk14 != 0x80) {
            func_800EB760(man);
            man->unk18++;
            break;
        }
        func_8011A2E4(man, SLOT_PTR(Man, arg0->unk30), arg0->unk20, D_80159240[arg0->unk0]);
        if ((arg0->unk22 & 0x10) || func_800ED9C4()) {
            man->unk9C |= 1;
        }
        if (man->unk9C & 3) {
            man->unk9C |= 4;
            func_800EB948(man, -1);
        }
        break;
    case 3:
        if (man->unk78 & 0x20) {
            anim = 0x315F;
        } else if (SLOT_PTR(Man, arg0->unk30)->unk14 == 0x80) {
            anim = (man->unk9C & 1) ? 0x3165 : 0x3167;
        } else {
            anim = 0x3167;
        }
        func_8012F848(man, anim, 0);
        man->unk18++;
    case 4:
        man->unk80 |= 1;
        func_8012C928(man, 2.0f, 0, 2);
        func_8012F660(arg0, 0);
        break;
    }
}
