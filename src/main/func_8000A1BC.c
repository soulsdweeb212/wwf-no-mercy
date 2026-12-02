#include "common.h"

typedef struct Obj {
    u32 unk0;
    s32 unk4;
} Obj;

extern u32 D_8009EDD8;

void func_8000093C(void *);
void func_80008214(u8 *);

void func_8000A1BC(Obj *obj) {
    if (obj->unk0 != 0) {
        if (obj->unk0 >= D_8009EDD8 && obj->unk0 < D_8009EDD8 + 0xDC0) {
            func_80008214(obj->unk0);
        }
        func_8000093C(obj->unk4);
        obj->unk4 = 0;
        obj->unk0 = 0;
    }
}
