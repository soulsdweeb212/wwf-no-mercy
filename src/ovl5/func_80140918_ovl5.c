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

void func_80010120(Image *);
void bzero(void *, s32);
extern Ent D_8016CBD0[0x50];

/* Gives image arg0 up; its cache entry is freed with the last user. */
void func_80140918_ovl5(Image *arg0) {
    s32 i;
    Ent *p;

    if (arg0->unk0 != 0 || arg0->unk4 != 0) {
        for (p = D_8016CBD0, i = 0; i < 0x50; p++, i++) {
            if (p->unk8.unk0 == arg0->unk0 && p->unk8.unk4 == arg0->unk4) {
                if (--p->unk4 == 0) {
                    func_80010120(&p->unk8);
                    bzero(p, 0x10);
                }
                arg0->unk0 = 0;
                arg0->unk4 = 0;
                return;
            }
        }
        arg0->unk0 = 0;
        arg0->unk4 = 0;
    }
}
