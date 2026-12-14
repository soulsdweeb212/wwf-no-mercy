#include "common.h"

#ifdef TARGET_PC
typedef SceneNode Obj; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct Obj {
    char pad0[0x10];
    void *unk10;
} Obj;
#endif
typedef struct Model {
    u8 unk0;
    char pad1[0xF];
    void *unk10;
    void *unk14;
    void *unk18;
    void *unk1C;
    void *unk20;
    void *unk24;
#ifdef TARGET_PC
    char pad28[offsetof(ModelPart, pool) - offsetof(ModelPart, unk28)];
#else
    char pad28[8];
#endif
#ifdef TARGET_PC
    /* PC: unk30 is the address of a pool; the record is a model part (port.h's ModelPart). */
    void *unk30;
} Model;
_Static_assert(sizeof(Model) == sizeof(ModelPart) && offsetof(Model, unk24) == offsetof(ModelPart, pal),
               "Model's layout");
#else
    s32 unk30;
} Model;
#endif

void func_8000093C(void *);
void func_80001684(void *, s8);

#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. */
void func_8000D3F8(void *node, void *part) {
    Obj *obj = node;
    Model *model = part;
#else
void func_8000D3F8(Obj *obj, Model *model) {
#endif
    if (model->unk0 != 0) {
        model->unk0 = 0;
#ifdef TARGET_PC
        if (obj->dl != NULL) {
            func_8000093C(obj->dl);
            obj->dl = NULL;
        }
#else
        if (obj->unk10 != NULL) {
            func_8000093C(obj->unk10);
            obj->unk10 = NULL;
        }
#endif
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
