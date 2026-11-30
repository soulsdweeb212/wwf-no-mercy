#include "common.h"

typedef struct {
    u8 pad0[8];
    u8 unk8[0x10];
    s32 unk18;
    u8 pad1C[0xC8];
    s32 unkE4[2];
    u8 padEC[0x50];
} Obj;

void func_8000093C(void *);
void func_8000FFE4(void *);
void func_80140918_ovl5(s32 *);
void func_801407C0_ovl5(s32 *);
void func_80142F24_ovl5(void);
void func_80145058_ovl5(void);
extern Obj *D_8016CA20;
extern Obj *D_8016CA24[2];
extern Obj *D_8016CA2C;
extern Obj *D_8016CA30;
extern u8 D_8016CA80[];
extern void *D_8016CBB8[3];

/* Frees every object. */
void func_80138CC0_ovl5(void) {
    s32 i;
    Obj *p;

    for (p = D_8016CA20, i = 0; i < 0x50; p++, i++) {
        func_80140918_ovl5(p->unkE4);
        func_8000FFE4(p->unk8);
    }
    for (p = D_8016CA24[0], i = 0; i < 0x41; p++, i++) {
        func_80140918_ovl5(p->unkE4);
        func_8000FFE4(p->unk8);
    }
    for (p = D_8016CA24[1], i = 0; i < 0x41; p++, i++) {
        func_80140918_ovl5(p->unkE4);
        func_8000FFE4(p->unk8);
    }
    for (p = D_8016CA2C, i = 0; i < 0x19; p++, i++) {
        func_80140918_ovl5(p->unkE4);
        p->unk18 = 0;
        func_8000FFE4(p->unk8);
    }
    for (p = D_8016CA30, i = 0; i < 3; i++) {
        func_801407C0_ovl5(p->unkE4);
        func_8000FFE4(p->unk8);
        p++;
        if (D_8016CBB8[i] != NULL) {
            func_8000093C(D_8016CBB8[i]);
            D_8016CBB8[i] = NULL;
        }
    }
    func_80142F24_ovl5();
    func_80145058_ovl5();
    func_8000FFE4(D_8016CA80);
}
