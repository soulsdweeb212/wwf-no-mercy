#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Image;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 pad5[3];
    Image unk8;
} Ent;

void bzero(void *, s32);
void func_8000F944(Image *, s16, s16);
void func_80140918_ovl5(Image *);
extern Ent D_8016CBD0[0x50];

/* Image (arg0, arg1) into arg2: from the cache, or loaded into a free entry (always loaded when arg3 & 0x1000). */
void func_801407C8_ovl5(s16 arg0, s16 arg1, Image *arg2, s32 arg3) {
    s32 i;
    Ent *p = D_8016CBD0;
    Ent *empty = NULL;

    if (arg2->unk0 != 0 || arg2->unk4 != 0) {
        func_80140918_ovl5(arg2);
    }
    for (i = 0; i < 0x50; p++, i++) {
        if (empty == NULL && p->unk4 == 0) {
            empty = p;
        }
        if (p->unk0 == arg0 && p->unk2 == arg1 && !(arg3 & 0x1000)) {
            p->unk4++;
            *arg2 = p->unk8;
            return;
        }
    }
    if (empty != NULL) {
        bzero(empty, 0x10);
        func_8000F944(&empty->unk8, arg0, arg1);
        empty->unk0 = arg0;
        empty->unk2 = arg1;
        empty->unk4 = 1;
        *arg2 = empty->unk8;
    } else {
        arg2->unk0 = 0;
        arg2->unk4 = 0;
    }
}
