#include "common.h"

#ifdef TARGET_PC
/* PC: the record is a model part (port.h's ModelPart), whose addresses take 8 bytes each. As on the N64, everything
 * but its last field, the pool, is cleared. */
void func_8000C4FC(void *part) {
    ModelPart *model = part;

    model->loaded = 0;
    model->triCount = 0;
    model->vtxCount = 0;
    model->firstVtx = 0;
    model->unk4 = 0;
    model->unk5 = 0;
    model->unk6 = 0;
    model->texWidth = 0;
    model->texHeight = 0;
    model->texSize = 0;
    model->block = NULL;
    model->vtx = NULL;
    model->dl = NULL;
    model->tri = NULL;
    model->tex = NULL;
    model->pal = NULL;
    model->unk28 = 0;
    model->unk2C = 0;
}
#else
typedef struct Model {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    char pad7;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Model;

void func_8000C4FC(Model *model) {
    model->unk0 = 0;
    model->unk1 = 0;
    model->unk2 = 0;
    model->unk3 = 0;
    model->unk4 = 0;
    model->unk5 = 0;
    model->unk6 = 0;
    model->unk8 = 0;
    model->unkA = 0;
    model->unkC = 0;
    model->unk10 = 0;
    model->unk14 = 0;
    model->unk18 = 0;
    model->unk1C = 0;
    model->unk20 = 0;
    model->unk24 = 0;
    model->unk28 = 0;
    model->unk2C = 0;
}
#endif
