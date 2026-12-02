#include "common.h"

typedef struct Obj {
    char pad0[0x10];
    void *unk10;
} Obj;
typedef struct Model {
    u8 unk0;
    char pad1[0xF];
    void *unk10;
    void *unk14;
    void *unk18;
    void *unk1C;
    void *unk20;
    void *unk24;
    char pad28[8];
    s32 unk30;
} Model;

void func_8000093C(void *);
void func_80001684(void *, s8);

void func_8000D3F8(Obj *obj, Model *model) {
    if (model->unk0 != 0) {
        model->unk0 = 0;
        if (obj->unk10 != NULL) {
            func_8000093C(obj->unk10);
            obj->unk10 = NULL;
        }
        func_80001684(obj, 0);
        if (model->unk10 != NULL) {
            func_8000093C(model->unk10);
            model->unk10 = NULL;
            model->unk14 = NULL;
            model->unk18 = NULL;
            model->unk1C = NULL;
        } else {
            if (model->unk14 != NULL) {
                if (model->unk30 == 0) {
                    func_8000093C(model->unk14);
                }
                model->unk14 = NULL;
            }
            if (model->unk18 != NULL) {
                if (model->unk30 == 0) {
                    func_8000093C(model->unk18);
                }
                model->unk18 = NULL;
            }
            if (model->unk1C != NULL) {
                if (model->unk30 == 0) {
                    func_8000093C(model->unk1C);
                }
                model->unk1C = NULL;
            }
        }
        if (model->unk20 != NULL) {
            func_8000093C(model->unk20);
            model->unk20 = NULL;
        }
        if (model->unk24 != NULL) {
            func_8000093C(model->unk24);
            model->unk24 = NULL;
        }
    }
}
