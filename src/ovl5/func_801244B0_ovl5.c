#include "common.h"

typedef struct {
    u8 pad0[0x2B0];
    u16 unk2B0;
    u8 pad2B2[0x170];
    s16 unk422;
    s16 unk424;
    s16 unk426;
    s16 unk428;
    s16 unk42A;
    s16 unk42C;
    s16 unk42E;
    s16 unk430;
    s16 unk432;
    s16 unk434;
    s16 unk436;
    s16 unk438;
    s16 unk43A;
    u8 unk43C;
    u8 unk43D;
    u8 unk43E;
    u8 unk43F;
    u8 unk440;
    u8 unk441;
    u8 unk442;
    u8 unk443;
    u8 unk444;
    u8 unk445;
    s32 unk448[4];
    s32 unk458[4];
    u8 unk468[4];
    u8 pad46C[0x7EC];
    s16 unkC58;
    s16 unkC5A;
    s16 unkC5C;
    s16 unkC5E;
    s16 unkC60;
    s16 unkC62;
    s16 unkC64;
    s16 unkC66;
    s16 unkC68;
    s16 unkC6A;
    s16 unkC6C;
    s16 unkC6E;
    s16 unkC70;
    s16 unkC72;
    s16 unkC74;
    s16 unkC76;
    s16 unkC78;
    s16 unkC7A;
    s16 unkC7C;
    s16 unkC7E;
    s16 unkC80;
    s16 unkC82;
    s16 unkC84;
    s16 unkC86;
    s16 unkC88;
    s16 unkC8A;
    s16 unkC8C;
    s16 unkC8E;
    s16 unkC90;
    s16 unkC92;
    s16 unkC94;
    s16 unkC96[4];
    s16 unkC9E[4];
    s16 unkCA6;
    s16 unkCA8;
} Scene;

void func_801244B0_ovl5(Scene *arg0) {
    s32 i;

    arg0->unk422 = arg0->unkC5A;
    arg0->unk424 = arg0->unkC68;
    arg0->unk426 = arg0->unkC60 >> 1;
    arg0->unk428 = arg0->unkC5E;
    arg0->unk42A = arg0->unkC66;
    arg0->unk42C = arg0->unkC6A > 2;
    arg0->unk42E = arg0->unkC6E;
    arg0->unk430 = arg0->unkC70;
    arg0->unk432 = arg0->unkC72;
    arg0->unk434 = arg0->unkC74;
    arg0->unk436 = arg0->unkC76;
    arg0->unk438 = arg0->unkC7A;
    arg0->unk43A = arg0->unkC7E;
    arg0->unk43C = arg0->unkC82;
    arg0->unk43D = arg0->unkC84;
    arg0->unk43E = arg0->unkC86;
    arg0->unk43F = arg0->unkC88;
    arg0->unk440 = arg0->unkC8A;
    arg0->unk441 = arg0->unkC8C;
    arg0->unk442 = arg0->unkC8E;
    arg0->unk443 = arg0->unkC90;
    arg0->unk444 = arg0->unkC92;
    arg0->unk445 = arg0->unkC94;
    arg0->unk448[0] = arg0->unkC96[0];
    arg0->unk448[1] = arg0->unkC96[1];
    arg0->unk448[2] = arg0->unkC96[2];
    arg0->unk448[3] = arg0->unkC96[3];
    arg0->unk458[0] = arg0->unkC9E[0];
    arg0->unk458[1] = arg0->unkC9E[0];
    arg0->unk458[2] = arg0->unkC9E[1];
    arg0->unk458[3] = arg0->unkC9E[3];
    for (i = 0; i < 4; i++) {
        if (arg0->unk448[i] == 0) {
            arg0->unk448[i] = 1;
            arg0->unk458[i] = 0;
            arg0->unk468[i] = 1;
        } else {
            arg0->unk468[i] = 0;
        }
    }
}
