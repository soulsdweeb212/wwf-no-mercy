#include "common.h"

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Item;

typedef struct {
    Item unk0[6];
    u16 unk30;
    u16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
    Src unk68[7];
} S800A3E48;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

extern S800A3E48 D_800A3E48;
extern S800AA050 D_800AA050;
extern Src D_801062F0;
extern s32 D_80158208;
#ifdef TARGET_PC
/* PC: D_8015B824 is no variable of its own: 0x8015B818 to 0x8015B827 is one object of four s32, and this is
 * its last. */
extern s32 D_8015B818[4];
#define D_8015B824 D_8015B818[3]
#else
extern s32 D_8015B824;
#endif
extern Item D_8015B9E8;

Item *func_800E35A8_ovl1(Src *, s32);
void bcopy(void *, void *, s32);

void func_8013C200_ovl3(void) {
    Src *src = &D_800A3E48.unk68[D_800AA050.unk34];
    s32 n = D_80158208;
    s32 i;

    bcopy(src, &D_801062F0, 0x34);
    D_8015B9E8.unk0 = D_8015B824;
    if (D_8015B9E8.unk6 != 0) {
        n--;
    } else if (n >= 7) {
        for (i = 1; i < 5; i++) {
            bcopy(&src->unk0[i + 1], &src->unk0[i], 8);
        }
    }
    bcopy(&D_8015B9E8, func_800E35A8_ovl1(src, n), 8);
    if (n < 0x79) {
        src->unk30 = n;
    }
}
