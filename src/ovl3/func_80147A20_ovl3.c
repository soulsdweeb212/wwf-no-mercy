#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} Ent;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x10];
    s8 unk1C;
} Bracket;

/* pairs: kind (1, 2), row */
extern s8 D_80151574[];
extern s8 D_80151584[];
extern s8 D_80151594[];
extern s8 D_801515A8[];
extern s8 D_801515BC[];
extern s8 D_801515D4[];
extern s8 D_801515EC[];
extern s8 D_80151608[];
extern Ent D_80151630[][4];
extern Ent D_801516E4[][4];
extern Ent D_801517E8[][4];
extern Ent D_8015193C[][4];
extern Ent D_80151AE0[][4];
extern Ent D_80151CD4[][4];
extern Ent D_80151F18[][4];
extern Ent D_8015201C[][4];
extern Ent D_80152170[][4];
extern Ent D_80152314[][4];
extern Ent D_80152508[][4];

/* row, tab and kind stay unset for other counts */
s32 func_80147A20_ovl3(Bracket *arg0, s8 arg1, s16 (*arg2)[2]) {
    Ent (*tab)[4];
    s8 row;
    s8 kind;

    if (arg0->unk8 == 0) {
        if (arg1 >= arg0->unk4 - 1) {
            return 0;
        }
        switch (arg0->unk4) {
            case 3:
                tab = D_80151630;
                break;
            case 4:
                tab = D_801516E4;
                break;
            case 5:
                tab = D_801517E8;
                break;
            case 6:
                tab = D_8015193C;
                break;
            case 7:
                tab = D_80151AE0;
                break;
            case 8:
                tab = D_80151CD4;
                break;
        }
        row = arg1;
        kind = 1;
    } else {
        if (arg1 >= arg0->unk4 + arg0->unk8 - 2) {
            return 0;
        }
        switch (arg0->unk4 + arg0->unk8) {
            case 9:
                if (D_80151574[arg1 * 2] == 1) {
                    tab = D_801517E8;
                    kind = 1;
                } else {
                    tab = D_80151F18;
                    kind = 2;
                }
                row = D_80151574[arg1 * 2 + 1];
                break;
            case 10:
                if (D_80151584[arg1 * 2] == 1) {
                    tab = D_801517E8;
                    kind = 1;
                } else {
                    tab = D_8015201C;
                    kind = 2;
                }
                row = D_80151584[arg1 * 2 + 1];
                break;
            case 11:
                if (D_80151594[arg1 * 2] == 1) {
                    tab = D_8015193C;
                    kind = 1;
                } else {
                    tab = D_8015201C;
                    kind = 2;
                }
                row = D_80151594[arg1 * 2 + 1];
                break;
            case 12:
                if (D_801515A8[arg1 * 2] == 1) {
                    tab = D_8015193C;
                    kind = 1;
                } else {
                    tab = D_80152170;
                    kind = 2;
                }
                row = D_801515A8[arg1 * 2 + 1];
                break;
            case 13:
                if (D_801515BC[arg1 * 2] == 1) {
                    tab = D_80151AE0;
                    kind = 1;
                } else {
                    tab = D_80152170;
                    kind = 2;
                }
                row = D_801515BC[arg1 * 2 + 1];
                break;
            case 14:
                if (D_801515D4[arg1 * 2] == 1) {
                    tab = D_80151AE0;
                    kind = 1;
                } else {
                    tab = D_80152314;
                    kind = 2;
                }
                row = D_801515D4[arg1 * 2 + 1];
                break;
            case 15:
                if (D_801515EC[arg1 * 2] == 1) {
                    tab = D_80151CD4;
                    kind = 1;
                } else {
                    tab = D_80152314;
                    kind = 2;
                }
                row = D_801515EC[arg1 * 2 + 1];
                break;
            case 16:
                if (D_80151608[arg1 * 2] == 1) {
                    tab = D_80151CD4;
                    kind = 1;
                } else {
                    tab = D_80152508;
                    kind = 2;
                }
                row = D_80151608[arg1 * 2 + 1];
                break;
        }
    }
    tab += row;
    if (kind == 1) {
        (*arg2)[0] = (*tab)[0].unk0;
        (*arg2)[1] = (*tab)[0].unk4;
        arg2++;
        (*arg2)[0] = (*tab)[2].unk0;
        (*arg2)[1] = (*tab)[2].unk4;
        arg2++;
        (*arg2)[0] = (*tab)[3].unk0;
        (*arg2)[1] = (*tab)[3].unk4;
    } else {
        (*arg2)[0] = (*tab)[0].unk8;
        (*arg2)[1] = (*tab)[0].unkC;
        arg2++;
        (*arg2)[0] = (*tab)[2].unk8;
        (*arg2)[1] = (*tab)[2].unkC;
        arg2++;
        (*arg2)[0] = (*tab)[1].unk8;
        (*arg2)[1] = (*tab)[1].unkC;
    }
    return 1;
}
