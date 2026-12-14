#include "common.h"

typedef struct Sub9C { char pad[0x9C]; u16 unk9C; } Sub9C;
typedef struct Actor {
    char pad0[4]; s32 unk4; s32 unk8; char padC[0xC]; u32 unk18; char pad1C[0x64];
    u16 unk80; char pad82[8]; u16 unk8A; char pad8C[0x16]; s16 unkA2; char padA4[0x10];
    s16 unkB4; char padB6[0x33]; u8 unkE9;
} Actor;
typedef struct Task {
    s32 unk0; char pad4[0x10]; s32 unk14; char pad18[0xA]; u16 unk22; char pad24[8];
    SLOT_OF(Actor) unk2C; SLOT_OF(Sub9C) unk30;
} Task;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Actor *, s32, s32);
#endif
s32 func_8011241C(Actor *, Sub9C *, s32);
void func_80132C30(Actor *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 and func_80130878 */
void func_8012C9B0(Actor *, Sub9C *, s32, f32, s32, s32);
s32 func_80130878(Actor *, s32);
#endif
void func_800EB77C(Actor *, s32, Sub9C *, s32);
s32 func_80132E24(Actor *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 and func_8012C928 */
void func_800EC698(Actor *, s32, s32);
void func_8012C928(Actor *, f32, s32, s32);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
void func_8012CA7C(Actor *, Sub9C *, s32, s32);
#endif

void func_801254C4(Task *t) {
    Actor *a = SLOT_PTR(Actor, t->unk2C);
    Sub9C *b = SLOT_PTR(Sub9C, t->unk30);
    s32 anim;
    u16 f;

    switch (a->unk18) {
    case 0:
        if (b->unk9C & 8) {
            anim = 0x317A;
            a->unk18 = 6;
        } else {
            anim = 0x316C;
            a->unk18++;
        }
        func_8012F848(a, anim, 3);
        break;
    case 1:
        if (a->unkA2 <= 0) {
            func_8012F848(a, 0x316E, 1);
            a->unkB4 = func_8011241C(a, b, 6);
            func_80132C30(a, 0, 0);
            a->unk18++;
        }
        break;
    case 2:
        a->unk80 |= 0x180;
        func_8012C9B0(a, b, 0, 4.0f, 0, 0xFFFFE);
        f = b->unk9C;
        if (f & 1) {
            func_8012F848(a, 0x3170, 1);
            a->unk18++;
        } else if (f & 0x10) {
            func_8012F848(a, (a->unk8A & 2) ? 0x3178 : 0x3176, 1);
            a->unk18 = 4;
            a->unk8 = a->unk4;
        } else if (f & 4) {
            func_8012F848(a, 0x3172, 1);
            a->unk18 = 5;
        } else if (f & 2) {
            func_8012F848(a, func_80130878(a, 0), 1);
            func_800EB77C(a, 0x5F, b, 0x60);
        } else if (func_80132E24(a, t->unk22)) {
            if (t->unk14) {
                a->unkB4 = 0;
            } else if (a->unkE9 & 1) {
                b->unk9C |= 1;
            } else {
                b->unk9C |= 2;
                func_800EC698(a, t->unk0, 0xA8);
            }
        }
        break;
    case 4:
        func_8012C928(a, 2.0f, 0, 2);
        func_8012F660(t, 0x7A00);
        break;
    case 3: case 5: case 6:
        func_8012CA7C(a, b, 0, 0);
        func_8012F660(t, 0);
        break;
    }
}
