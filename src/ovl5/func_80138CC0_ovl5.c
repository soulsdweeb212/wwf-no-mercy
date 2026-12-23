#include "common.h"

#ifdef TARGET_PC
/* PC: the objects are port_decls.h's LayerObjects; their pictures are port.h's SpritePairs. D_8016CA80 is the node of
 * the object D_8016CA78 (port_decls.h). */
void func_8000093C(void *);
void func_8000FFE4(void *);
void func_80140918_ovl5(SpritePair *picture);
void func_801407C0_ovl5(SpritePair *picture);
void func_80142F24_ovl5(void);
void func_80145058_ovl5(void);
extern LayerObject *D_8016CA20;
extern LayerObject *D_8016CA24[2];
extern LayerObject *D_8016CA2C;
extern LayerObject *D_8016CA30;
#define D_8016CA80 (&D_8016CA78.node)
extern void *D_8016CBB8[3];
#else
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
#endif

/* Frees every object. */
#ifdef TARGET_PC
/* PC: the fields of LayerObject by name; each layer's objects by index from its pointer. */
void func_80138CC0_ovl5(void) {
    s32 i;

    for (i = 0; i < 0x50; i++) {
        func_80140918_ovl5(&D_8016CA20[i].picture);
        func_8000FFE4(&D_8016CA20[i].node);
    }
    for (i = 0; i < 0x41; i++) {
        func_80140918_ovl5(&D_8016CA24[0][i].picture);
        func_8000FFE4(&D_8016CA24[0][i].node);
    }
    for (i = 0; i < 0x41; i++) {
        func_80140918_ovl5(&D_8016CA24[1][i].picture);
        func_8000FFE4(&D_8016CA24[1][i].node);
    }
    for (i = 0; i < 0x19; i++) {
        func_80140918_ovl5(&D_8016CA2C[i].picture);
        D_8016CA2C[i].node.dl = NULL;
        func_8000FFE4(&D_8016CA2C[i].node);
    }
    for (i = 0; i < 3; i++) {
        func_801407C0_ovl5(&D_8016CA30[i].picture);
        func_8000FFE4(&D_8016CA30[i].node);
        if (D_8016CBB8[i] != NULL) {
            func_8000093C(D_8016CBB8[i]);
            D_8016CBB8[i] = NULL;
        }
    }
    func_80142F24_ovl5();
    func_80145058_ovl5();
    func_8000FFE4(D_8016CA80);
}
#else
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
#endif
