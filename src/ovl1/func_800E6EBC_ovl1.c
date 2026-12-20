#include "common.h"

typedef struct {
    u8 pad0[0x30C];
    s16 unk30C;
    u8 pad30E[0xA];
} Ent;

void func_8000E6D0(s16, s16, s16, s32);
void func_8010684C_ovl5(s32);
void func_8010FD18_ovl2(s32, s32, s32);
void func_80110200_ovl2(s32);
void func_801104E8_ovl2(void);
void func_8011B9E8_ovl3(s32, s32, s32);
void func_8011E988_ovl2(s32);
extern s32 D_8009ED1C;
extern s32 D_800F2950;
extern s32 D_800F6350;
extern s32 D_800F6364;
extern s32 D_800F6368;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801056D4[4]; the N64's names of its entries 1 and 2 reach them through it (pc_rules
 * 3.8), and entry 0 is written [0]. */
#define D_801056D6 D_801056D4[1]
#define D_801056D8 D_801056D4[2]
#else
extern s16 D_801056D4;
extern s16 D_801056D6;
extern s16 D_801056D8;
#endif
extern s32 D_801056E0;
extern Ent *D_80106128;
extern s32 D_801064B0[];
extern s32 D_80106660[];

void func_800E6EBC_ovl1(void) {
    s32 i;

    D_800F6364 = 0;
#ifdef TARGET_PC /* PC: D_801056D4 is an array of 4: its entry 0 by index */
    func_8000E6D0(D_801056D4[0], D_801056D6, D_801056D8, 0xFF);
#else
    func_8000E6D0(D_801056D4, D_801056D6, D_801056D8, 0xFF);
#endif
    switch (D_8009ED1C) {
    case 0:
        func_801104E8_ovl2();
        break;
    case 1:
        D_800F6350 = 1;
        func_8010FD18_ovl2(0, D_801064B0[0], D_80106660[0]);
        if (D_801064B0[1] >= 0) {
            func_8010FD18_ovl2(1, D_801064B0[1], D_80106660[1]);
            func_80110200_ovl2(2);
        } else {
            func_80110200_ovl2(1);
        }
        break;
    case 2:
        if ((D_801056E0 == -9) | (D_801056E0 == -14)) {
            D_800F6350 = 0;
        } else {
            D_800F6350 = 1;
        }
        for (i = 0; i < 4; i++) {
            func_8010FD18_ovl2(i, D_801064B0[i], D_80106660[i]);
        }
        break;
    case 3:
        switch (D_801056E0) {
        case -13:
        case -7:
            D_800F6350 = 1;
            break;
        default:
            D_800F6350 = 0;
            break;
        }
        for (i = 0; i < 4; i++) {
            func_8011B9E8_ovl3(i, D_801064B0[i], D_80106660[i]);
        }
        break;
    case 4:
        if ((D_801056E0 == -13) | (D_801056E0 == -16)) {
            D_800F6350 = 1;
        } else {
            D_800F6350 = 0;
        }
        for (i = 0; i < 4; i++) {
            func_8010684C_ovl5(i);
        }
        break;
    case 5:
        for (i = 0; i < 4; i++) {
            func_8011E988_ovl2(i);
        }
        break;
    }
    D_80106128[D_800F2950 & 3].unk30C = 1;
    D_800F6368 = D_801056E0;
}
