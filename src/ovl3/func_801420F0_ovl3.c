#include "common.h"

typedef struct {
    s8 unk0[2];
    s8 unk2;
    s8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[4];
} Row;

typedef struct {
    u8 unk0[0x31];
    u8 unk31[0x17];
    s16 unk48;
    u8 unk4A[4];
} Info;

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x3B];
} Part;

void bzero(void *, s32);
void func_8001AC44(u8 *, s8 *);
s8 func_80141AA0_ovl3(s32);
s32 func_80141B58_ovl3(s32, s8 *);
extern Part *D_8015ABAC;
extern s8 D_80105A00[];
extern s8 D_801064E0[];
extern s8 *D_8015B898;
extern Info *D_80106510;
extern Row D_8014F7B0[];

/* func_801420F0_ovl3 - name: readLooksIntoEditor()
 *
 * Unpacks the current costume's looks (D_80106510 +0x31, func_8001AC44) and fills the editor's choices D_80105A00 and
 * colours D_801064E0 for the 13 parts (func_80141AA0_ovl3, func_80141B58_ovl3), then the extra parts 0xD to 0x13 or,
 * when D_801064E0[0x1B] is set, a fixed set (inferred: a mask).
 */
void func_801420F0_ovl3(void) {
    Part *p = D_8015ABAC;
    s32 i;
    s32 n;

    bzero(D_80105A00, 0x15);
    bzero(D_801064E0, 0x30);
    func_8001AC44(D_80106510->unk31, D_8015B898);
    for (i = 0; i < 0xD; i++) {
        D_80105A00[i] = func_80141AA0_ovl3(i);
        if (D_8014F7B0[i].unk3 != 0) {
            func_80141B58_ovl3(i, &D_801064E0[D_8014F7B0[i].unk2]);
        }
    }
    func_80141B58_ovl3(0xD, &D_801064E0[0x1A]);
    if (D_801064E0[0x1B] != 0) {
        D_80105A00[0xD] = 1;
        D_80105A00[0xE] = 0x5B;
        D_80105A00[0xF] = 2;
        D_80105A00[0x10] = 0xD;
    } else {
        for (i = 0, n = 0xD; i < 7; i++, n++) {
            D_80105A00[n] = func_80141AA0_ovl3(n);
            if (D_8014F7B0[n].unk3 != 0) {
                func_80141B58_ovl3(n, &D_801064E0[D_8014F7B0[n].unk2]);
            }
        }
        p[11].unk4C = 0;
    }
}
