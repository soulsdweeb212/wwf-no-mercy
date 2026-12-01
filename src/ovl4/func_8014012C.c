#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Place {
    Vec3 pos;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Place;                                /* 0x1C */
typedef struct Item {
    s32 unk0;                           /* kind, -1 = free */
    s32 unk4;                           /* kind shown, 0x19 = ladder */
    s32 unk8;                           /* holder */
    s32 unkC;                           /* last holder */
    s32 unk10;                          /* last one hit */
    s32 unk14;                          /* men on it */
    s32 unk18;
    s32 unk1C;                          /* frame counter */
    u16 unk20;
    char pad22[0x22];
    Place unk44;                        /* position */
    Place unk60;                        /* speed */
    Place unk7C;                        /* acceleration */
    char pad98[0x1C];
} Item;                                 /* 0xB4 */
extern s32 D_80097EC0;
extern s16 *D_8014DFEC[4];              /* {chance, kind} */
extern s8 D_8014DFFC[4];                /* how many items */
extern s8 D_8014E000[4];                /* how many spots */
extern s16 *D_8014E04C[4];              /* {x, y, z} */
extern s32 D_80159628;
extern Item D_8016AE10[];
s32 func_80025674(s32, s32);
s32 func_8012DFF4(void);
void func_80140000(s32);
void func_801400C4(s32);

/* puts the items of the place on the floor */
void func_8014012C(s32 arg0) {
    s32 kinds[4];
    s32 spots[4];
    Item *item;
    s32 place;
    s16 *list;
    s16 *p;
    s32 sum;
    s32 n;
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        func_801400C4(i);
        if (arg0 != 0) {
            func_80140000(i);
        }
    }
    if ((D_80097EC0 & 0x100000) && D_80159628 < 10) {
        item = &D_8016AE10[3];
        if (D_80097EC0 & 0x1000000) {
            D_8016AE10[3].unk0 = 0x16;
            D_8016AE10[3].unk4 = 0x16;
            D_8016AE10[3].unk44.unkC = 0;
            D_8016AE10[3].unk44.unk10 = 0x800;
            D_8016AE10[3].unk44.unk14 = 0x400;
            D_8016AE10[3].unk44.pos.y = 500.0f;
        } else {
            D_8016AE10[3].unk0 = 0xE;
            D_8016AE10[3].unk4 = 0xE;
            D_8016AE10[3].unk44.unkC = -0x400;
            D_8016AE10[3].unk44.unk10 = 0;
            D_8016AE10[3].unk44.unk14 = 0;
            D_8016AE10[3].unk44.pos.y = 520.0f;
        }
        item->unk20 = 0x28;
        item->unk1C = 10000;
        item->unk44.pos.x = 0.0f;
        item->unk44.pos.z = 0.0f;
        D_8016AE10[6].unk0 = 0x19;
        D_8016AE10[6].unk4 = 0x19;
        D_8016AE10[6].unk20 = 0x8104;
        D_8016AE10[6].unk1C = 10000;
        D_8016AE10[6].unk44.pos.x = 0.0f;
        D_8016AE10[6].unk44.pos.y = 126.0f;
        D_8016AE10[6].unk44.pos.z = 450.0f;
        D_8016AE10[6].unk44.unkC = -0x400;
        D_8016AE10[6].unk44.unk10 = 0;
        D_8016AE10[6].unk44.unk14 = 0x3F4;
        D_8016AE10[6].unk44.unk18 = 0x400;
        func_80025674(0, 1);
    } else if (D_80159628 >= 0x14 && D_80159628 < 0x18) {
        place = D_80159628 - 0x14;
        list = D_8014DFEC[place];
        for (i = 0; i < D_8014DFFC[place]; i++) {
            p = list;
            n = func_8012DFF4();
            sum = 0;
            do {
                sum += *p++;
                if (n < sum) {
                    for (j = 0; j < i; j++) {
                        if (*p == kinds[j]) {
                            break;
                        }
                    }
                    if (j == i) {
                        kinds[i] = *p;
                        break;
                    }
                    p = list;
                    n = func_8012DFF4();
                    sum = 0;
                } else {
                    p++;
                }
            } while (sum < 1000);
        }
        for (i = 0; i < D_8014DFFC[place]; i++) {
            if (D_8014DFFC[place] == D_8014E000[place]) {
                spots[i] = i;
            } else {
                n = func_8012DFF4() % D_8014E000[place];
                for (j = 0; j < i; j++) {
                    if (n == spots[j]) {
                        break;
                    }
                }
                if (j == i) {
                    spots[i] = n;
                } else {
                    i--;
                }
            }
        }
        for (i = 0; i < D_8014DFFC[place]; i++) {
            list = D_8014E04C[place];
            item = &D_8016AE10[i];
            item->unk0 = kinds[i];
            item->unk4 = kinds[i];
            item->unk20 = 4;
            item->unk1C = 10000;
            item->unk44.pos.x = list[spots[i] * 3];
            item->unk44.pos.y = list[spots[i] * 3 + 1];
            item->unk44.pos.z = list[spots[i] * 3 + 2];
            item->unk44.unkC = 0;
            item->unk44.unk10 = 0;
            item->unk44.unk14 = 0;
            item->unk44.unk18 = func_8012DFF4() % 4096 - 0x800;
            item->unk60.pos.x = 0.0f;
            item->unk60.pos.z = 0.0f;
            item->unk7C.pos.x = 0.0f;
            item->unk7C.pos.z = 0.0f;
            item->unk60.pos.y = -5.25f;
            item->unk7C.pos.y = -1.75f;
            if (item->unk4 == 0x18) {
                item->unk44.pos.y += 20.0;
                item->unk44.unk14 = 0x400;
            }
            if (item->unk4 == 0x12) {
                item->unk44.pos.y += 50.0;
                item->unk44.unkC = -0x400;
            }
        }
    }
}
