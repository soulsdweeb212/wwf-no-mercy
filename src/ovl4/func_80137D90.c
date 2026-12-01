#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x6A];
    u16 unk82;
    char pad84[0x10];
    u16 unk94;
    u16 unk96;
    char pad98[8];
    s16 unkA0;
    char padA2[0x47];
    u8 unkE9;
    char padEA[8];
    u8 unkF2;
    char padF3[0x265];
} Man;                                  /* 0x358 */
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern Man D_80159990[];
extern s32 D_80159628;

s32 func_80137D90(Man *arg0) {
    s32 i;

    if ((D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40) && D_80159628 < 10 && !(arg0->unkE9 & 0x10)
        && (!(arg0->unk96 & 0xC0) || (arg0->unk96 & 0x400))) {
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1 && !(D_80159990[i].unk94 & 1) && (D_80159990[i].unkE9 & 0x10) && !(D_80159990[i].unk82 & 3)) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}
