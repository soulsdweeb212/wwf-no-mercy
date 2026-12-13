#include "common.h"

typedef struct { f32 x, y, z; } Vec3f;
typedef struct { f32 x; f32 z; s32 ang; } E12;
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
    Vec3f pos;
    char pad108[4];
    s32 unk10C;
    char pad110[0x154];
    char unk264[4];
} T;
typedef struct {
    char pad0[0x2C];
    T *unk2C;
    T *unk30;
} A;
extern E12 D_80146190[];
s32 func_80130364(A *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(T *, s32, s32);
#endif
s32 func_800EBCA8(T *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8012E374(Vec3f *, Vec3f *, s32, Vec3f *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132374 */
s32 func_80132374(A *, Vec3f *, s32);
#endif
void func_8012CA34(T *, T *, f32, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 and func_8012CA7C */
s32 func_800EBA84(T *, s32, s32, s32);
void func_8012CA7C(T *, T *, s32, s32);
#endif
void func_8012F660(A *, s32);

void func_80111AF0(A *a) {
    Vec3f v;
    Vec3f d;
    s32 r;
    s16 i;

    switch (a->unk2C->unk18) {
    case 0:
        a->unk2C->unk80 |= 1;
        a->unk2C->unk8A |= 0x100;
        func_8012F848(a->unk2C, func_80130364(a, 0, 0), 3);
        a->unk2C->unk18++;
        break;
    case 1:
        i = func_800EBCA8(a->unk30, a->unk2C->unk24);
        a->unk2C->unkCC = i;
        v.x = D_80146190[i].x;
        v.z = D_80146190[i].z;
        v.y = 0.0f;
        a->unk2C->unk2C = func_8012E13C(D_80146190[i].ang, a->unk30->unk10C);
        if (a->unk30->unk8A & 1) {
            v.x = -v.x;
            v.z = -v.z;
            a->unk2C->unk2C = func_8012E13C(a->unk2C->unk2C, 0x800);
        }
        func_8012E374(&a->unk30->pos, &v, a->unk30->unk10C, &d);
        d.y = a->unk2C->pos.y;
        func_80132374(a, &d, 0);
        a->unk2C->unk18++;
    case 2:
        a->unk2C->unk80 |= 1;
        a->unk2C->unk8A |= 0x100;
        func_8012CA34(a->unk2C, a->unk30, 2.0f, a->unk2C->unk264, 2);
        r = func_80132374(a, 0, 1);
        r += func_800EBA84(a->unk2C, a->unk2C->unk2C, 0x71, 0);
        if (r == 2) {
            func_8012F848(a->unk2C, 0x2F88, 2);
            a->unk2C->unk18++;
        }
        break;
    case 3:
        if (a->unk2C->unkA2 <= 0) {
            T *p;
            s32 k;
            s32 anim;
            a->unk2C->unkCC = func_800EBCA8(a->unk30, a->unk2C->unk24);
            p = a->unk2C;
            k = p->unkCC * 2;
            anim = k + 0x304E;
            if (a->unk30->unk8A & 1) {
                anim = k + 0x3046;
            }
            func_8012F848(p, anim, 0);
            a->unk2C->unk9C |= 1;
            a->unk2C->unk18++;
        }
        break;
    case 4:
        func_8012CA7C(a->unk2C, a->unk30, 0, 0);
        func_8012F660(a, 0);
        break;
    }
}
