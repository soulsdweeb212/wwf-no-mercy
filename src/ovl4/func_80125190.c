#include "common.h"

typedef struct SE {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    char pad82[8];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
} SE;
typedef struct SO {
    s32 unk0;
    s32 unk4;
    char pad8[0x18];
    u16 unk20;
    u16 unk22;
    char pad24[8];
    SLOT_OF(SE) unk2C;
    SLOT_OF(Ent358) unk30;
    char pad34[4];
    s32 unk38;
} SO;
extern s32 D_80159280[];
extern Ent358 D_80159990[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8, func_8012C9B0 and func_8012F848 */
s32 func_801128C8(SE *, Ent358 *, s32);
void func_8012F848(SE *, s32, s32);
void func_8012C9B0(SE *, Ent358 *, s32, f32, s32, s32);
#endif
s32 func_800ED9C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
s32 func_80130878(Ent358 *, s32);
#endif
void func_80125748(SE *, Ent358 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074, func_8012C928 and func_8012CA7C */
void func_8012CA7C(SE *, Ent358 *, s32, s32);
void func_8012C928(SE *, f32, s32, s32);
void func_80112074(s32, SE *);
#endif
void func_8012F660(SO *, s32);

void func_80125190(SO *a) {
    SE *e;
    Ent358 *s;
    s32 v;

    e = SLOT_PTR(SE, a->unk2C);
    s = SLOT_PTR(Ent358, a->unk30);
    switch (e->unk18) {
    case 0:
        D_80159280[a->unk0] = a->unk4;
        if (func_801128C8(e, s, 10)) {
            v = 0x316B;
            e->unk18++;
        } else {
            v = 0x3179;
            e->unk18 = 6;
            e->unk9C |= 8;
        }
        func_8012F848(e, v, 3);
        break;
    case 1:
        func_8012C9B0(e, s, 0, 4.0f, 0, 0xFFFFE);
        if (e->unkA2 <= 0) {
            func_8012F848(e, 0x316D, 1);
            e->unk9C &= 0xFFEB;
            e->unk18++;
        }
        break;
    case 2:
        e->unk80 |= 0x140;
        if ((e->unk9C & 1) || (a->unk22 & 0x10) || func_800ED9C4()) {
            e->unk9C |= 1;
            func_8012F848(e, 0x316F, 1);
            e->unk18++;
        } else if (e->unk9C & 0x10) {
            func_8012F848(e, (e->unk8A & 2) ? 0x3177 : 0x3175, 1);
            e->unk18 = 4;
        } else if (e->unk9C & 4) {
            func_8012F848(e, 0x3171, 1);
            e->unk18 = 5;
        } else if (e->unk9C & 2) {
            func_8012F848(e, func_80130878(s, 1), 1);
        } else {
            func_80125748(e, &D_80159990[D_80159280[a->unk0]], a->unk20);
        }
        break;
    case 3:
        func_8012CA7C(e, s, 0, 0);
        func_8012F660(a, 0);
        break;
    case 4:
        func_8012C928(e, 2.0f, 0, 2);
        func_8012F660(a, 0);
        break;
    case 5:
        func_8012CA7C(e, &D_80159990[D_80159280[a->unk0]], 0, 0);
        if (e->unkA2 == 1) {
            func_80112074(SLOT_PTR(void, a->unk38), e);
        }
        func_8012F660(a, 0x200);
        break;
    case 6:
        func_8012CA7C(e, s, 0, 0);
        func_8012F660(a, 0x259);
        break;
    }
}
