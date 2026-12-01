#include "common.h"

typedef struct {
    u8 pad0[0x74];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    u8 unk0[0x16];
    u8 unk16[0x20];
} Career;

typedef struct {
    u8 pad0[0x124];
    u8 *unk124;
} Game;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

typedef struct {
    u8 pad0[0x28];
    u8 unk28[0x1A];
    u8 unk42[8][0x18];
} Match;

extern Part *D_80159A9C;
extern u8 *D_80106698[][2];
extern Game D_800A9478;
extern s16 D_8015897C;
extern S800AA050 D_800AA050;
extern Career D_80158170[];
extern u8 D_80105E18[];
extern u8 D_80105E3A[];
extern Match D_800A8788;
extern s32 D_8015820C;

u8 *func_8000BBF0(int);

/* the text that a text entry screen edits */
u8 *func_8013DC74_ovl3(s32 arg0) {
    u8 *text = NULL;

    switch (arg0) {
    case 0x510A:
        text = D_80106698[D_80159A9C[3].unk74][D_80159A9C[3].unk76];
        break;
    case 0x510B:
        text = D_800A9478.unk124 + 0x26;
        break;
    case 0x510C:
        text = func_8000BBF0(D_8015897C);
        break;
    case 0x510F:
        text = D_80158170[D_800AA050.unk38].unk16;
        break;
    case 0x5102:
    case 0x5111:
    case 0x5112:
    case 0x5113:
    case 0x5116:
        text = D_80105E18;
        break;
    case 0x5103:
    case 0x5117:
        text = D_80105E3A;
        break;
    case 0x5118:
        text = D_800A8788.unk28;
        break;
    case 0x5119:
        text = D_800A8788.unk42[D_8015820C];
        break;
    case 0x510D:
        text = D_80158170[D_800AA050.unk38].unk0;
        break;
    }
    return text;
}
