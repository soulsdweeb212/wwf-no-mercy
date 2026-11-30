#include "common.h"

typedef struct {
    char pad0[0x264];
    s16 unk264;
    char pad266[4];
    s16 unk26A;
    char pad26C[0x43];
    u8 unk2AF[0x69];
} Ent318;

u8 *func_8000B530(s32, s32);
void func_8001A9A0(u8 *, u8 *);
void func_800E31C4_ovl1(s32);
extern Ent318 *D_80106128;

void func_80107160_ovl5(s32 arg0, s32 arg1) {
    Ent318 *p = &D_80106128[arg0];
    s32 i;

    if (arg1 != 0) {
        i = 0;
        while (TRUE) {
            func_8001A9A0(p->unk2AF, func_8000B530(p->unk264, i) + 0x31);
            i++;
            if (i >= 4) {
                break;
            }
        }
    } else {
        func_8001A9A0(p->unk2AF, func_8000B530(p->unk264, p->unk26A) + 0x31);
    }
    func_800E31C4_ovl1(p->unk264);
}
