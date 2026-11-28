#include "common.h"

typedef struct Key {
    s32 id;
    u8 pad4[0xE];
    u16 unk12;
    u16 unk14;
    u16 unk16;
    s32 unk18;
} Key;
extern Key *D_80091C84;
void func_80008694(Key *);

Key *func_80009E88(s32 arg0, s32 arg1) {
    Key k;
    Key *p;
    s32 i;

    k.id = arg0;
    k.unk12 = arg1;
    func_80008694(&k);
    i = 0;
    p = D_80091C84;
    for (; i < 0x80; i++, p++) {
        if (p->id == arg0 && p->unk12 == arg1 && p->unk18 == k.unk18 && p->unk14 == k.unk14) {
            return p;
        }
    }
    p = D_80091C84;
    for (i = 0; i < 0x80; i++, p++) {
        if (p->id == 0) {
            p->unk14 = k.unk14;
            p->unk18 = k.unk18;
            return p;
        }
    }
    return NULL;
}
