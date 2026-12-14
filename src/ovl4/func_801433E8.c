#include "common.h"

typedef struct SS {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    char padC[8];
    s32 unk14;
    s32 unk18;
    char pad1C[4];
    u16 unk20;
    char pad22[0x22];
    f32 unk44[3];
    char pad50[0x64];
} SS;
typedef struct SE {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x10];
    s32 unk2C;
    char pad30[0xC];
    s32 unk3C;
    char pad40[0x44];
    u16 unk84;
    char pad86[0x1C];
    s16 unkA2;
    char padA4[0x2C];
    s16 unkD0;
    char padD2[0x4E];
    char unk120[4];
} SE;
typedef struct SO {
    char pad0[0x2C];
    SLOT_OF(SE) unk2C;
} SO;
extern SS D_8016AE10[];
extern f32 D_8014E07C[][3];
extern f32 D_8014E094[][3];
extern u8 D_8016B928;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84, func_8012C928, func_8012EA9C and func_8012F848 */
void func_8012C928(SE *, f32, s32, s32);
s32 func_8012EA9C(void *, f32 *);
void func_8012F848(SE *, s32, s32);
void func_800EBA84(SE *, s32, s32, s32);
#endif
void func_800EB948(SE *, s32);
s32 func_800EDC84(s32);
void func_8001B1D8(s32);
void func_8001F264(s32);
void func_8012DCC0(s32);
void func_80140694(SE *, s32);
void func_80025674(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(SE *);
#endif
void func_8012F660(SO *, s32);

void func_801433E8(SO *o) {
    SE *e;
    SS *s;
    f32 *p;
    s32 n;
    s32 m;
    s32 k;
    s32 v;
    u16 fl;
    u16 fl2;

    e = SLOT_PTR(SE, o->unk2C);
    s = &D_8016AE10[e->unk3C];
    func_8012C928(e, 4.0f, 0, 0xFFFFE);
    switch (e->unk18) {
    case 0:
        fl = e->unk84;
        if (fl & 6) {
            if (fl & 2) {
                e->unkD0 = 0;
            } else {
                e->unkD0 = 1;
            }
            p = D_8014E07C[e->unkD0];
        } else if (fl & 0x18) {
            if (fl & 8) {
                e->unkD0 = 0;
            } else {
                e->unkD0 = 1;
            }
            p = D_8014E094[e->unkD0];
        } else {
            if (s->unk4 == 0x19 && (s->unk20 & 0x100)) {
                e->unk84 = fl | 1;
            }
            p = s->unk44;
        }
        e->unk2C = func_8012EA9C(e->unk120, p);
        n = 0x305B;
        if (e->unk84 & 1) {
            n = 0x32A2;
        }
        func_8012F848(e, n, 3);
    case 1:
        func_800EBA84(e, e->unk2C, 0xE3, 0);
        if (e->unkA2 >= 2) {
            return;
        }
        k = s->unk8;
        m = 3;
        if (k == -1 && !(s->unk20 & 0x4000)) {
            fl2 = e->unk84;
            if (fl2 & 1) {
                v = s->unk14;
                if (v != k || s->unk18 != v) {
                    func_800EB948(e, 3);
                    return;
                }
            } else if (fl2 & 6) {
                if (func_800EDC84(e->unkD0)) {
                    if (e->unk84 & 2) {
                        D_8016B928 &= 0xFE;
                    } else {
                        D_8016B928 &= 0xFD;
                    }
                    s->unk0 = 0x13;
                    s->unk4 = 0x13;
                    func_8001B1D8(e->unkD0);
                    func_8012DCC0(e->unkD0);
                } else {
                    func_800EB948(e, 3);
                    return;
                }
            } else if (fl2 & 0x18) {
                if (fl2 & 8) {
                    D_8016B928 &= 0xDF;
                } else {
                    D_8016B928 &= 0xBF;
                }
                s->unk0 = 0xB;
                s->unk4 = 0xB;
                func_8001F264(e->unkD0);
                func_8012DCC0(e->unkD0 + 5);
            }
            func_80140694(e, 8);
            if (s->unk4 == 0x19) {
                func_80025674(1, 4);
                s->unk20 &= 0x7FFF;
            }
            m = 2;
        }
        func_800EB948(e, m);
        return;
    case 2:
        if (e->unk84 & 1) {
            n = 0x32A3;
        } else {
            n = func_80142E24(e) + 0x305C;
        }
        break;
    case 3:
        n = 0x3060;
        if (e->unk84 & 1) {
            n = 0x32A4;
        }
        break;
    default:
        return;
    }
    func_8012F848(e, n, 3);
    func_8012F660(o, 0);
}
