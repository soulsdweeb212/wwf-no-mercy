#include "common.h"

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    u8 pad48[0x18];
    u16 unk60;
    u8 pad62[6];
    void *unk68;
    u8 pad6C[0x1C];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
} Menu;

typedef struct {
    s8 unk0;
    u8 unk1;
    s8 unk2[4];
    u16 unk6;
} Mark;

extern s16 D_800457A4;
extern u16 D_80158338;
extern Part *D_8015B2FC;
extern Mark D_8015B7D0[7];
extern s32 D_8014BAD4[];
s32 func_80036110(void);

void func_8010C71C_ovl3(Menu *arg0, s32 arg1) {
    if (D_800457A4 >= 5) {
        return;
    }
    if (D_800457A4 >= 2) {
        Part *q = D_8015B2FC;
        Part *p = &arg0->unk14[arg1];
        s32 i;
        s32 j;

        if (D_80158338 != 0) {
            Mark *mark = D_8015B7D0;

            for (i = 0; i < 7; q++, mark++, i++) {
                if (mark->unk0 == 0) {
                    q->unk60 = i + 0x8700;
                    q->unk40 = p->unk40;
                    q->unk44 = p->unk44;
                    q->unk68 = D_8014BAD4;
                    mark->unk0 = 1;
                    mark->unk1 = D_800457A4;
                    mark->unk6 = D_80158338;
                    for (j = 0; j < 4; j++) {
                        mark->unk2[j] = func_80036110() % 15 + 10;
                    }
                    return;
                }
            }
        }
    }
}
