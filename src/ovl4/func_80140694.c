#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Looks {
    char pad0[8];
    s8 unk8;
    s8 unk9;
} Looks;
typedef struct Man {
    char pad0[0x3C];
    s32 unk3C;
    char pad40[0x9E - 0x40];
    s16 unk9E;
    char padA0[0xEF - 0xA0];
    u8 unkEF;
    char padF0[0x114 - 0xF0];
    Vec3 unk114[28];
    char pad264[0x2E4 - 0x264];
    SLOT_OF(Looks) unk2E4;
} Man;
typedef struct Item {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u16 unk20;
    char pad22[0x44 - 0x22];
    Vec3 unk44;
    char pad50[0xB4 - 0x50];
} Item;                                 /* 0xB4 */
extern Item D_8016AE10[];
extern u8 D_8014DF80[];
extern s8 D_8014E05C[];
extern s8 D_8014E064[];
extern s32 D_80097EC0;
s32 func_80025C48(s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
s32 func_801409B8(void);

/* gives the man an item: 8 from the floor, 4 his own, otherwise a random one */
s32 func_80140694(Man *man, s32 flags) {
    s8 kinds[0x28];
    Item *item;
    s32 i;
    s32 n;
    s32 id;
    s32 kind;

    if (flags & 8) {
        D_8016AE10[man->unk3C].unk8 = man->unk9E;
        D_8016AE10[man->unk3C].unkC = man->unk9E;
        D_8016AE10[man->unk3C].unk20 = 0;
        D_8016AE10[man->unk3C].unk14 = -1;
        D_8016AE10[man->unk3C].unk18 = -1;
        man->unkEF |= D_8014DF80[D_8016AE10[man->unk3C].unk4];
        return 1;
    }
    if (flags & 4) {
        if (SLOT_PTR(Looks, man->unk2E4)->unk8 == 0) {
            return 0;
        }
        kind = D_8014E05C[SLOT_PTR(Looks, man->unk2E4)->unk8 - 1];
    } else if (SLOT_PTR(Looks, man->unk2E4)->unk9 != 0 && func_8012E040(800)) {
        kind = SLOT_PTR(Looks, man->unk2E4)->unk9 - 1;
    } else {
        for (i = 0, n = 0; (kind = D_8014E064[i]) != -1; i++) {
            if (func_80025C48(kind)) {
                switch (kind) {
                case 0xE:
                case 0x16:
                    if (D_80097EC0 & 0x100000) {
                        continue;
                    }
                }
                kinds[n++] = kind;
            }
        }
        kind = kinds[func_8012DFF4() % n];
    }
    id = func_801409B8();
    if (id != -1) {
        man->unk3C = id;
        item = &D_8016AE10[id];
        item->unk0 = kind;
        item->unk8 = man->unk9E;
        item->unkC = man->unk9E;
        item->unk44 = man->unk114[17];
        man->unkEF |= D_8014DF80[kind];
        if (flags & 2) {
            item->unk4 = item->unk0;
        }
        return 1;
    }
    return 0;
}
