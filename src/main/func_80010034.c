#include "common.h"

typedef struct Sprite {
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
} Sprite;

void func_8000093C(void *);

void func_80010034(Sprite *sprite) {
    if (sprite->unk0 != 0) {
        sprite->unk0 = 0;
        if (sprite->unk10 != NULL) {
            func_8000093C(sprite->unk10);
            sprite->unk10 = NULL;
            sprite->unk14 = NULL;
            sprite->unk18 = NULL;
            sprite->unk1C = NULL;
        } else {
            if (sprite->unk14 != NULL) {
                if (sprite->unk30 == 0) {
                    func_8000093C(sprite->unk14);
                }
                sprite->unk14 = NULL;
            }
            if (sprite->unk18 != NULL) {
                if (sprite->unk30 == 0) {
                    func_8000093C(sprite->unk18);
                }
                sprite->unk18 = NULL;
            }
            if (sprite->unk1C != NULL) {
                if (sprite->unk30 == 0) {
                    func_8000093C(sprite->unk1C);
                }
                sprite->unk1C = NULL;
            }
        }
        if (sprite->unk20 != NULL) {
            func_8000093C(sprite->unk20);
            sprite->unk20 = NULL;
        }
        if (sprite->unk24 != NULL) {
            func_8000093C(sprite->unk24);
            sprite->unk24 = NULL;
        }
    }
}
